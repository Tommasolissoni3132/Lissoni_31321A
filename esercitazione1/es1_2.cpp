#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <ctime>
#include <cstdlib>
#include "random.h"

using namespace std;

//funzione che calcola la media su N valori generati con diverse distribuzioni

double sum_N_dist(Random &rand, int size, char ch){

    double s = 0.0;

    if(ch == 'e'){
        for(int i = 0; i < size; i++){
            s += rand.Exponential(1); //calcolo con distribuzione esponenziale
        }
    }else if(ch == 'l'){
        for(int i = 0; i < size; i++){
            s += rand.Lorentzian(0, 1); //calcolo con distribuzione lorentziana
        }
    }else if(ch == 'd'){
        for(int i = 0; i < size; i++){
            s += int(rand.Rannyu(1, 6)); //calcolo con distribuzione uniforme
        }
    }else cerr << "Errore, inserire un carattere valido." << endl;

    return s/size;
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

   int N = 100; //numero totale di valori generati

   int M = 10000; //numero di calcoli di S_N 

   ofstream distribution("distribution.dat");

   if(distribution.is_open()){

        for(int i = 0; i < M; i++){
            //stampa su file in tre colonne dei valori calcolati di S_N con le varie distribuzioni
            distribution << sum_N_dist(rnd, N, 'd') << "  " << sum_N_dist(rnd, N, 'e') << "  " << sum_N_dist(rnd, N, 'l') << endl; 
        }
   }

   distribution.close();
 
   rnd.SaveSeed();
   return 0;
}