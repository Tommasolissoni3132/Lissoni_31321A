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
#include <cmath>
#include <vector>
#include "random.h"

using namespace std;

double f(double x){ //funzione del modello
   return 2.0 * x + 1.0; 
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

   //parametri della rete neurale
   int N_train = 5000;
   int epochs = 5000;
   double sigma = 0.2;
   double learning_rate = 0.01;
   
   //vettori per il training della rete neurale
   vector<double> x_train(N_train);
   vector<double> y_train(N_train);
   
   //inizializzazione dei vettori
   for(int i = 0; i < N_train; i++){

      x_train[i] = rnd.Rannyu(-1.0, 1.0);
      y_train[i] = f(x_train[i]) + rnd.Gauss(0, sigma); //aggiunta di un rumore distribuito gaussianamente

   }

   //inizializzazione dei parametri

   double w = 0.0;
   double b = 0.0;

   ofstream output("parameters.dat");  

   //inizio del training
   for(int epoch = 0; epoch < epochs; epoch++){

      double grad_w = 0.0;
      double grad_b = 0.0;
      double loss = 0.0;
      //ciclo sugli N_train training del modello con i dati
      for(int i = 0; i < N_train; i++){
         
         double y_pred = w * x_train[i] + b; //y della predizione con il corrente valore di w e b

         double error = y_pred - y_train[i]; //errore rispetto ai dati originali

         loss += pow(error, 2); //definizione della perdita

         grad_w += 2.0 * error * x_train[i]; //aggiornamento dei gradienti dei parametri da determinare
         grad_b += 2.0 * error;
      }

      loss /= N_train;
      grad_w /= N_train;
      grad_b /= N_train;

      w -= learning_rate * grad_w; //aggiornamento dei parametri sfruttando i gradienti dei parametri
      b -= learning_rate * grad_b;

      output << loss << " " << w << " " << b << endl; //stampa su file dei valori della loss e dei parametri in funzione delle epochs

   }

   output.close();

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
