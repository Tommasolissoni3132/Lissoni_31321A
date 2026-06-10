#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include "random.h"

using namespace std;

//funzione che rappresenta la funzione integranda

double f(double x){
   return M_PI/2 * cos(M_PI/2 * x);
}

//funzione che rappresenta la distribuzione scelta per l'importance sampling

double p(double x){
   return 2*(1 - x);
}

//funzione che calcola l'errore statistico 

double error(double av2, double av, int index){
   if(index == 0){
      return 0;
   }else{
      return sqrt((av2 - pow(av, 2))/index);
   }
}

//funzione che aggiorna i valori degli array della media, della media del quadrato e dell'errore

void update_averages(double * average, double * avg_sqrd, double * err, double * sum_prog, double * sum_prog_sqrd, int size){

   for(int i = 0; i < size; i++){
      if(i == 0){
         average[i] = sum_prog[i];
         avg_sqrd[i] = sum_prog_sqrd[i];
      }else{
         average[i] = (average[i-1]*i + sum_prog[i])/(i+1); //aggiornamento dei valori della media in funzione del numero di blocchi 
         avg_sqrd[i] = (avg_sqrd[i-1]*i + sum_prog_sqrd[i])/(i+1); //aggiornamento dei valori della media al quadrato in funzione del numero di blocchi
      }
      err[i] = error(avg_sqrd[i], average[i], i); //aggiornamento degli errori
   }
}

//funzione che scrive in un file i valori della media e gli errori

void Write_on_File(string filename, int size, double * arr, double * err){

   ofstream output(filename);

   if(output.is_open()){
      for(int i = 0; i < size; i++){
         output << arr[i] << "  " << err[i] << endl;
      }
   }

   output.close();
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


   int M = 100000; //numero totale di lanci
   int N = 100; //numero totale di blocchi
   int L = (int)M/N; //numero di lanci per blocco

   double sum; //contatore

   double sum_prog[N]; //media per ogni blocchi
   double sum_prog_sqrd[N]; //media del quadrato per ogni blocco
   double error_prog[N] = {0.0}; //errore in funzione del numero di blocchi

   double avg[N] = {0.0}; //media in funzione del numero di blocchi
   double avg_2[N] = {0.0}; //media del quadrato in funzione del numero di blocchi

   for(int i = 0; i < N; i++){
      
      sum = 0.0;

      for(int j = 0; j < L; j++){
         sum += f(rnd.Rannyu()); //aggiornamento del contatore con il valore della funzione per il calcolo del valor medio
      }

      sum_prog[i] = sum/L; //media per ogni blocco
      sum_prog_sqrd[i] = pow(sum_prog[i], 2); //media del quadrato per ogni blocco

   }

   update_averages(avg, avg_2, error_prog, sum_prog, sum_prog_sqrd, N); //aggiornamento degli array della media e degli errori

   Write_on_File("uniform.dat", N, avg, error_prog); //scrittura dei valori calcolati su un file

   double imp_avg[N] = {0.0}; //array della media per l'importance sampling
   double imp_avg_sqrd[N] = {0.0}; //array della media dei quadrati
   double err_imp[N] = {0.0}; //array degli errori

   double r; //variabile random tra 0 e 1
   double x; //variabile random distribuita secondo p(x)

   for(int i = 0; i < N; i++){
      sum = 0.0;

      for(int j = 0; j < L; j++){

         r = rnd.Rannyu();
         x = 1.0 - sqrt(1.0 - r);
         sum += f(x)/p(x); //calcolo della media di f/p per il calcolo dell'integrale con l'importance sampling
      }

      sum_prog[i] = sum/L; //calcolo della media per ogni blocco
      sum_prog_sqrd[i] = pow(sum_prog[i], 2); //calcolo della media del quadrato
   }

   update_averages(imp_avg, imp_avg_sqrd, err_imp, sum_prog, sum_prog_sqrd, N); //aggiornamento dei vettori di media ed errori in funzione del numero di blocchi

   Write_on_File("importance.dat", N, imp_avg, err_imp); //scrittura su file dei valori calcolati

   rnd.SaveSeed();
   return 0;
}
