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

double mu = 1.0; //definizione dei parametri della funzione d'onda
double sigma = 1.0;

double delta = 6.5; //grandezza degli step 

int attempted = 0; //contatori per l'acceptance del metodo di calcolo dell'energia
int accepted = 0;

double V(double x){ //potenziale 
   return pow(x, 4) - 2.5*pow(x, 2);
}

double psi(double x){ //ansatz per la funzione d'onda
   return exp(-1.0 * pow((x - mu), 2) / (2.0 * pow(sigma, 2))) + exp(-1.0 * pow((x + mu), 2) / (2.0 * pow(sigma, 2)));
}

double psi_sqrd(double x){ //modulo quadro(funzione reale) della funzione d'onda
   return pow(psi(x), 2);
}

double psi_2_der(double x){ //derivata seconda della funzione d'onda
   return ((pow(x - mu, 2) / pow(sigma, 4)) - (1.0 / (pow(sigma, 2)))) * exp(-1.0 * pow(x - mu, 2) / (2.0 * pow(sigma, 2) )) + ((pow(x + mu, 2) / pow(sigma, 4)) - (1.0 / (pow(sigma, 2)))) * exp(-1.0 * pow(x + mu, 2) / (2.0 * pow(sigma, 2) ));
}

double energy(double x){ //calcolo dell'energia in funzione di x con h=1
   return -0.5 * psi_2_der(x) / psi(x) + V(x);
}

double metro(double xold, Random & rnd){ //algoritmo di metropolis

   double xnew = xold + delta * (rnd.Rannyu() - 0.5); //evoluzione della x in funzione del parametro di evoluzione
   double A = min(1.0, psi_sqrd(xnew) / psi_sqrd(xold)); //calcolo del valore di acceptance per fare lo step

   attempted ++; 

   //passo dell'algoritmo di metropolis

   if(rnd.Rannyu() < A){
      accepted ++;
      return xnew;
   } 
   else return xold;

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


   //parametri per il data blocking
   int n_blocks = 100;
   int n_steps = 10000;

   double x = 0.0; 

   ofstream out("Energy8_1.dat");

   //vettore per la media dei blocchi
   vector <double> block_avg(n_blocks);

   for(int i = 0; i < 5000; i++) x = metro(x, rnd); //evoluzione degli step

   for (int i = 0; i < n_blocks; i++) {

      double sum = 0.0;

      for (int j = 0; j < n_steps; j++) {
         x = metro(x, rnd);
         sum += energy(x);
      }

      block_avg[i] = sum / n_steps; //media dei blocchi

      //media progressiva
      double prog_avg = 0.0;
      double prog_avg2 = 0.0;

      for (int k = 0; k <= i; k++) {
         prog_avg += block_avg[k];
         prog_avg2 += block_avg[k] * block_avg[k];
      }

      prog_avg /= (i + 1);
      prog_avg2 /= (i + 1);

      double err = 0.0;
      if (i != 0) {
         err = sqrt((prog_avg2 - prog_avg * prog_avg) / i); //calcolo dell'errore statistico
      }

      out << i+1 << " " << prog_avg << " " << err << endl;
   }

   cout << "Acceptance rate: " << accepted/double(attempted) << endl;

   out.close();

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
