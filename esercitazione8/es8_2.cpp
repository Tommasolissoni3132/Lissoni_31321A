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

double delta = 2.5;

double V(double x){ //potenziale
   return pow(x, 4) - 2.5*pow(x, 2);
}

double psi(double x, double mu, double sigma){ //funzione d'onda
   return exp(-1.0 * pow((x - mu), 2) / (2.0 * pow(sigma, 2))) + exp(-1.0 * pow((x + mu), 2) / (2.0 * pow(sigma, 2)));
}

double psi_sqrd(double x, double mu, double sigma){ //funzione d'onda al quadrato
   return pow(psi(x, mu, sigma), 2);
}

double psi_2_der(double x, double mu, double sigma){ //derivata seconda della funzione d'onda
   return ((pow(x - mu, 2) / pow(sigma, 4)) - (1.0 / (pow(sigma, 2)))) * exp(-1.0 * pow(x - mu, 2) / (2.0 * pow(sigma, 2) )) + ((pow(x + mu, 2) / pow(sigma, 4)) - (1.0 / (pow(sigma, 2)))) * exp(-1.0 * pow(x + mu, 2) / (2.0 * pow(sigma, 2) ));
}

double energy(double x, double mu, double sigma){ //calcolo dell'energia in funzione di x
   return -0.5 * psi_2_der(x, mu, sigma) / psi(x, mu, sigma) + V(x);
}

double metro(double xold, Random & rnd, double mu, double sigma, int &accepted, int &attempted){ //algoritmo di metropolis

   double xnew = xold + delta * (rnd.Rannyu() - 0.5); //aggiornamento della variabile x
   double A = min(1.0, psi_sqrd(xnew, mu, sigma) / psi_sqrd(xold, mu, sigma)); //acceptance per faro lo step dell'algoritmo di metropolis

   attempted ++;

   //step di metropolis
   if(rnd.Rannyu() < A){
      accepted ++;
      return xnew;
   } 
   else return xold;

}
//funzione per computare l'energia in funzione di x e in funzione dei parametri mu e sigma che si vogliono trovare. Si effettua anche il data blocking
pair <double, double> compute_energy(double sigma, double mu, Random & rnd, int n_blocks = 50, int n_steps = 2000){
    
   double x = 0.0;

   int accepted = 0, attempted = 0;

   for(int i = 0; i < 2000; i++) x = metro(x, rnd, mu, sigma, accepted, attempted); //equilibrazione dell'algoritmo metropolis

   vector <double> block_avg(n_steps);

   for(int i=0;i<n_blocks;i++){

       double sum = 0.0;

      for(int j=0;j<n_steps;j++){
         x = metro(x, rnd, mu, sigma, accepted, attempted);
         sum += energy(x, mu, sigma); 
      }

      block_avg[i] = sum / n_steps; //evoluzione delle medie per blocco
   }
   //media progressiva
   double avg=0.0, avg2=0.0;

   for(int i=0;i<n_blocks;i++){
      avg  += block_avg[i];
      avg2 += block_avg[i]*block_avg[i];
   }

   avg  /= n_blocks;
   avg2 /= n_blocks;

   double err = sqrt((avg2 - avg*avg)/(n_blocks-1)); //calcolo dell'errore statistico

   double acc_rate = double(accepted)/attempted;
   cout << "Acceptance rate = " << acc_rate << endl;

   return {avg, err}; //ritorna sia il valore medio dell'energia per blocco che l'errore per blocco
}

void sample_distribution(double sigma, double mu, Random & rnd){ //funzione che sampla la distribuzione della funzione d'onda al quadrato

   ofstream out("x_samples.dat");

   double x = 0.0;
   int accepted=0, attempted=0;

   for(int i=0;i<5000;i++) x = metro(x, rnd, mu, sigma, accepted, attempted);

    for(int i=0;i<100000;i++){
        x = metro(x, rnd, mu, sigma, accepted, attempted); 
        out << x << endl;
    }

    out.close();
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

   ofstream energy_out("sa_energy.dat");
   ofstream traj_out("sa_traj.dat");

   double sigma = 1.0; //parametri di partenza
   double mu = 1.0;

   double T = 1.0; //parametri per l'evoluzione della temperatura
   double Tmin = 0.01;
   double alpha = 0.9;

   auto res = compute_energy(sigma,mu, rnd, 20,1000); 
   double E = res.first; //valore dell'energia
   double err = res.second; //valore dell'errore

   int step = 0;

   while(T > Tmin){ //ciclo sulle temperature per la minimizzazione dei parametri

        for(int i=0;i<20;i++){

            double sigma_new = fabs(sigma + 0.2*rnd.Gauss(0.0, 1.0)); //rumore gaussiano aggiunto a sigma
            double mu_new = fabs(mu + 0.2*rnd.Gauss(0.0, 1.0)); //rumore gaussiano aggiunto a mu

            auto res_new = compute_energy(sigma_new, mu_new, rnd, 20, 1000); 
            double E_new = res_new.first;
            double err_new = res_new.second;

            double dE = E_new - E; //calcolo della variazione di energia tra due step di temperatura

            if(dE < 0 || rnd.Rannyu() < exp(-dE/T)){ //evoluzione dei parametri
                sigma = sigma_new;
                mu = mu_new;
                E = E_new;
                err = err_new;
            }

            energy_out << step << " " << E << " " << err << endl;
            traj_out   << step << " " << sigma << " " << mu << endl;

            step++;
        }

        T *= alpha; //evoluzione della temperatura
    }

    ofstream final_out("final_energy.dat");

    int n_blocks = 100; //parametri del data blocking
    int n_steps  = 5000;

    double x = 0.0;
    int accepted=0, attempted=0;

    for(int i=0;i<5000;i++)  x = metro(x, rnd, mu, sigma, accepted, attempted); //equilibrazione

    vector<double> block_avg(n_blocks); //vettore del data blocking

   for(int i=0;i<n_blocks;i++){

      double sum=0.0;

      for(int j=0;j<n_steps;j++){
         x = metro(x, rnd, mu, sigma, accepted, attempted); 
         sum += energy(x, mu, sigma);
      }

      block_avg[i] = sum/n_steps; 

      //media progressiva

      double prog=0.0, prog2=0.0;

      for(int k=0;k<=i;k++){
         prog  += block_avg[k];
         prog2 += block_avg[k]*block_avg[k];
      }

      prog  /= (i+1);
      prog2 /= (i+1);

      double err=0.0;
      if(i!=0) err = sqrt((prog2-prog*prog)/i); //calcolo dell'errore

      final_out << i << " " << prog << " " << err << endl;
   }

   final_out.close();

   sample_distribution(sigma, mu, rnd); //sampling della distribuzione per l'istogramma

   energy_out.close();
   traj_out.close();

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