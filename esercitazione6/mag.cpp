#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include "random.h"

using namespace std;

class Ising1D{
   
   private:
      int N;
      double J;
      double h;
      double beta;

      vector<int> spin;

      int accepted;
      int attempted;
   
   public:
      Ising1D(int n, double j, double field, double temp, Random &rnd) : N(n), J(j), h(field), beta(1.0/temp), spin(n){
         accepted = 0;
         attempted = 0;

         initialize_random(rnd);
      }

      int Pbc(int i) const {
         if(i >= N) return i - N;
         if(i < 0) return i + N;

         return i;
      }

      void initialize_random(Random & rnd){
         
         for(int i = 0; i < N; i++){

            if(rnd.Rannyu() < 0.5) spin[i] = -1;
            else spin[i] = 1;

         }
      }

      void save_configuration(string filename){
         
         ofstream out(filename);
         for(int i = 0; i < N; i++){
            out << spin[i] << endl;
         }

         out.close();
      }

      bool load_configuration(string filename){
         
         ifstream in(filename);

         if(!in.good()) return false;
         
         for(int i = 0; i < N; i++) in >> spin[i];
         
         in.close();

         return true;
      }

      double delta_E(int i){
                
         return 2.0 * spin[i] * (J * (spin[Pbc(i-1)] + spin[Pbc(i+1)]) + h);
      }

      void metropolis_step(Random & rnd){
         
         for(int k = 0; k < N; k++){
            
            int i = int(rnd.Rannyu(0, N));

            double dE = delta_E(i);

            attempted++;

            if(dE < 0.0 || rnd.Rannyu() < exp(-beta * dE)){
               
               spin[i] *= -1;
               accepted++;
            }
         }
      }

      void gibbs_step(Random & rnd){
         
         for(int k = 0; k < N; k++){
            
            int i = int(rnd.Rannyu(0, N));

            double field_local = J * (spin[Pbc(i-1)] + spin[Pbc(i+1)]) + h;

            double p_up = 1.0 / (1.0 + exp(-2.0 * beta * field_local));

            if(rnd.Rannyu() < p_up) spin[i] = 1;
            else spin[i] = -1;
         }
      }

      double energy() const {
         
         double e = 0.0;

         for(int i = 0; i < N; i++){

            e += -J * spin[i] * spin[Pbc(i+1)] - 0.5 * h * (spin[i] + spin[Pbc(i+1)]);
        }

        return e;
      }

      double magnetization() const {
         
         double m = 0.0;

         for(int i = 0; i < N; i++){
            
            m += spin[i];
         }

         return m;
      }

      void set_temperature(double T){
         beta = 1.0 / T;
      }

      double acceptance(){
         if(attempted == 0) return 0.0;
         
         return double(accepted) / attempted;
      }


};      

double error(const vector <double> &ave, const vector <double> &ave2, int n){
         
      if(n == 0) return 0.0;

      return sqrt((ave2[n] - ave[n] * ave[n]) / n); 
}
 
int main (int argc, char *argv[]){

   Random rnd;
   int seed[4];
   int p1, p2;
   ifstream Primes("Primes");
   if (Primes.is_open()){
      Primes >> p1 >> p2 ;
   } else cerr << "PROBLEM: Unable to open Primes" << endl;
   Primes.close();

   ifstream input("seed.in");
   string property;
   if (input.is_open()){
      while ( !input.eof() ){
         input >> property;
         if( property == "RANDOMSEED" ){
            input >> seed[0] >> seed[1] >> seed[2] >> seed[3];
            rnd.SetRandom(seed,p1,p2);
         }
      }
      input.close();
   } else cerr << "PROBLEM: Unable to open seed.in" << endl;

   if(argc != 2){
      cerr << "Usage: ./ising <algorithm> " << endl;
      cerr << "algorithm: 1=Gibbs 2=Metropolis" << endl;
      return 1;
   }

   int N = 50;
   double J = 1.0;
   double h = 0.02;

   int nblk = 100;
   int nstep = 100000;

   int L = nstep / nblk;

   string algorithm;

   if(stoi(argv[1]) == 1) algorithm = "gibbs";
   else if(stoi(argv[1]) == 2) algorithm = "metro";   

   ofstream mag("mag_vs_T_" + algorithm + ".dat");

   for(double T = 0.5; T <= 2.0001; T += 0.1){
      
      Ising1D sys(N, J, h, T, rnd);

      sys.load_configuration("restart.dat");

      for(int i = 0; i < 5000; i++){
         
         if(algorithm == "metro") sys.metropolis_step(rnd);
         else if(algorithm == "gibbs") sys.gibbs_step(rnd);
         else{
            cerr << "Errore, nessun algoritmo selezionato." << endl;
            return 0;
         } 
      }

      vector<double> aveM(nblk,0.0);
      vector<double> aveM2(nblk,0.0);

      for(int iblk = 0; iblk < nblk; iblk++){

            double sumM=0.0;
            double sumM2=0.0;

            for(int istep = 0; istep < L; istep++){

                if(algorithm == "metro") sys.metropolis_step(rnd);
                else if(algorithm == "gibbs") sys.gibbs_step(rnd);
                else{
                  cerr << "Errore, nessun algoritmo selezionato." << endl;
                  return 0;
                }

                double M=sys.magnetization();

                sumM += M;
                sumM2 += M*M;
            }

            double blkM=sumM/L;

            aveM[iblk]= blkM / N;
      }

      vector<double> progM(nblk,0.0);
      vector<double> progM2(nblk,0.0);
      
      for(int i = 0; i < nblk; i++){

         for(int j = 0; j <= i; j++){

            progM[i] += aveM[j];
            progM2[i] += aveM[j] * aveM[j];
         }

            progM[i] /= (i + 1);
            progM2[i] /= (i + 1);

      }
         
      mag << T << " " << progM[nblk - 1] << " " << error(progM, progM2, nblk - 1) << endl;
      sys.save_configuration("restart.dat");

   }
   
   mag.close();
   

   rnd.SaveSeed();
   return 0;
}
