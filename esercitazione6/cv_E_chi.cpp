/****************************************************************
*****************************************************************
    _/    _/  _/_/_/  _/       Numerical Simulation Laboratory
   _/_/  _/ _/       _/       Physics Department
  _/  _/_/    _/    _/       Universita' degli Studi di Milano
 _/    _/       _/ _/       Prof. D.E. Galli
_/    _/  _/_/_/  _/_/_/_/ email: Davide.Galli@unimi.it
*****************************************************************
*****************************************************************/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include "random.h"

using namespace std;

class Ising1D{ // classe per il modello di Ising monodimensionale
   
   private:
      int N; //numero di spin
      double J; //valore di J
      double h; //campo esterno
      double beta; //inverso della temperatura

      vector<int> spin; //vettore degli spin

      int accepted; //variabili per l'acceptance
      int attempted;
   
   public:
      Ising1D(int n, double j, double field, double temp, Random &rnd) : N(n), J(j), h(field), beta(1.0/temp), spin(n){
         accepted = 0; //inizializzatore delle variabili 
         attempted = 0;

         initialize_random(rnd); //inizializzazione degli spin
      }

      int Pbc(int i) const { //periodic boundary conditions
         if(i >= N) return i - N;
         if(i < 0) return i + N;

         return i;
      }

      void initialize_random(Random & rnd){ //inizializzazione randomica degli spin
         
         for(int i = 0; i < N; i++){

            if(rnd.Rannyu() < 0.5) spin[i] = -1; //flip randomico degli spin
            else spin[i] = 1;

         }
      }

      void save_configuration(string filename){ //salva la configurazione degli spin
         
         ofstream out(filename);
         for(int i = 0; i < N; i++){
            out << spin[i] << endl;
         }

         out.close();
      }

      bool load_configuration(string filename){ //carica la configurazione degli spin
         
         ifstream in(filename);

         if(!in.good()) return false;
         
         for(int i = 0; i < N; i++) in >> spin[i];
         
         in.close();

         return true;
      }

      double delta_E(int i){ //variazione dell'energia 
                
         return 2.0 * spin[i] * (J * (spin[Pbc(i-1)] + spin[Pbc(i+1)]) + h);
      }

      void metropolis_step(Random & rnd){ //step di metropolis
         
         for(int k = 0; k < N; k++){ 
            
            int i = int(rnd.Rannyu(0, N)); //selezione casuale di uno spim

            double dE = delta_E(i); //variazione d'energia

            attempted++; //aggiornamento dell'acceptance

            if(dE < 0.0 || rnd.Rannyu() < exp(-beta * dE)){ //criterio per il flip dello spin
               
               spin[i] *= -1; //flip dello spin
               accepted++;
            }
         }
      }

      void gibbs_step(Random & rnd){ //step di Gibbd
         
         for(int k = 0; k < N; k++){
            
            int i = int(rnd.Rannyu(0, N)); //selezione di uno spin casuale

            double field_local = J * (spin[Pbc(i-1)] + spin[Pbc(i+1)]) + h; 

            double p_up = 1.0 / (1.0 + exp(-2.0 * beta * field_local)); //probabilità di gibbs

            if(rnd.Rannyu() < p_up) spin[i] = 1; //setting degli spin a seguito della probabilità
            else spin[i] = -1;
         }
      }

      double energy() const { //calcolo dell'energia
         
         double e = 0.0;

         for(int i = 0; i < N; i++){

            e += -J * spin[i] * spin[Pbc(i+1)] - 0.5 * h * (spin[i] + spin[Pbc(i+1)]); //energia totale per il modello di Ising
        }

        return e;
      }

      double magnetization() const { //calcolo della magnetizzazione 
         
         double m = 0.0;

         for(int i = 0; i < N; i++){
            
            m += spin[i];
         }

         return m;
      }

      void set_temperature(double T){
         beta = 1.0 / T; //setting dell'inverso della temperatura
      }

      double acceptance(){ //calcolo dell'acceptance
         if(attempted == 0) return 0.0;
         
         return double(accepted) / attempted;
      }


};      

double error(const vector <double> &ave, const vector <double> &ave2, int n){ //errore nel data blocking
         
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

   //parametri del modello di Ising
   int N = 50;
   double J = 1.0;
   double h = 0.0;

   //parametri del data blocking
   int nblk = 100;
   int nstep = 100000;

   int L = nstep / nblk;

   string algorithm;
   //scelta dell'algoritmo
   if(stoi(argv[1]) == 1) algorithm = "gibbs";
   else if(stoi(argv[1]) == 2) algorithm = "metro";   

   ofstream U("U_vs_T_" + algorithm + ".dat");
   ofstream cv("cv_vs_T_" + algorithm + ".dat");
   ofstream chi("chi_vs_T_" + algorithm + ".dat");

   //ciclo sulle temperature
   for(double T = 0.5; T <= 2.0001; T += 0.1){
      
      Ising1D sys(N, J, h, T, rnd); //inizializzazione del modello di Ising

      sys.load_configuration("restart.dat"); 

      //termalizzazione
      for(int i = 0; i < 5000; i++){
         
         if(algorithm == "metro") sys.metropolis_step(rnd);
         else if(algorithm == "gibbs") sys.gibbs_step(rnd);
         else{
            cerr << "Errore, nessun algoritmo selezionato." << endl;
            return 0;
         } 
      }

      //vettori per il data blocking delle varie grandezze
      vector<double> aveU(nblk,0.0);
      vector<double> aveU2(nblk,0.0);

      vector<double> aveC(nblk,0.0);
      vector<double> aveC2(nblk,0.0);

      vector<double> aveChi(nblk,0.0);
      vector<double> aveChi2(nblk,0.0);

      double beta=1.0/T;
      
      //data blocking
      for(int iblk = 0; iblk < nblk; iblk++){

            double sumE=0.0;
            double sumE2=0.0;
            double sumM=0.0;
            double sumM2=0.0;

            for(int istep = 0; istep < L; istep++){
               //step di metropolis o gibbs
               if(algorithm == "metro") sys.metropolis_step(rnd);
               else if(algorithm == "gibbs") sys.gibbs_step(rnd);
               else{
                  cerr << "Errore, nessun algoritmo selezionato." << endl;
                  return 0;
               }
               //calcolo dell'energia e della magnetizzazione dopo lo step
               double E=sys.energy();
               double M=sys.magnetization();

               sumE += E;
               sumE2 += E*E;

               sumM += M;
               sumM2 += M*M;
            }
            //medie per bloccos 
            double blkE=sumE/L;
            double blkE2=sumE2/L;
            
            double blkM2=sumM2/L;

            aveU[iblk]=blkE/N;

            aveC[iblk]= beta * beta * (blkE2 - blkE * blkE) / N;

            aveChi[iblk]= beta * blkM2 / N;
      }

      //vettori per le medie progressive

      vector<double> progU(nblk,0.0);
      vector<double> progU2(nblk,0.0);

      vector<double> progC(nblk,0.0);
      vector<double> progC2(nblk,0.0);

      vector<double> progChi(nblk,0.0);
      vector<double> progChi2(nblk,0.0);
      
      for(int i = 0; i < nblk; i++){

         for(int j = 0; j <= i; j++){

            //aggiornamento delle medie progressive

            progU[i] += aveU[j];
            progU2[i] += aveU[j] * aveU[j];

            progC[i] += aveC[j];
            progC2[i] += aveC[j] * aveC[j];

            progChi[i] += aveChi[j];
            progChi2[i] += aveChi[j] * aveChi[j];

         }

            progU[i] /= (i + 1);
            progU2[i] /= (i + 1);

            progC[i] /= (i + 1);
            progC2[i] /= (i + 1);

            progChi[i] /= (i + 1);
            progChi2[i] /= (i + 1);

      }
         
      U << T << " " << progU[nblk - 1] << " " << error(progU, progU2, nblk - 1) << endl;
      chi << T << " " << progChi[nblk - 1] << " " << error(progChi, progChi2, nblk - 1) << endl;
      cv << T << " " << progC[nblk - 1] << " " << error(progC, progC2, nblk - 1) << endl;

      sys.save_configuration("restart.dat"); //salvataggio della configurazione di spin

   }
   
   U.close();
   chi.close();
   cv.close();
   

   rnd.SaveSeed();
   return 0;
}

/****************************************************************
*****************************************************************
    _/    _/  _/_/_/  _/       Numerical Simulation Laboratory
   _/_/  _/ _/       _/       Physics Department
  _/  _/_/    _/    _/       Universita' degli Studi di Milano
 _/    _/       _/ _/       Prof. D.E. Galli
_/    _/  _/_/_/  _/_/_/_/ email: Davide.Galli@unimi.it
*****************************************************************
*****************************************************************/
