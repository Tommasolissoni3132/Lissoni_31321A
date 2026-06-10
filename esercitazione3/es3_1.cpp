#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <vector>
#include "random.h"

using namespace std;

//definizione delle variabili globali utilizzate

double S0 = 100.0; //asset price
double T = 1.0; //delivery time
double K = 100.0; //strike price
double r = 0.1; //interest rate
double sigma = 0.25; //volatility

//funzione che calcola il valore di S al tempo T

double S_T(Random &rnd, int choice){

   double Z; 

   if(choice == 1){
      Z = rnd.Gauss(0, 1); //variabile gaussiana
      return S0*exp((r - 0.5*pow(sigma, 2)) * T + sigma * Z*sqrt(T)); //formula per il calcolo di S(T) nel metodo diretto
   }else if(choice == 2){
      
      int steps = 100; //numero di suddivisioni dell'intervallo temporale
      double S = S0; //partenza al prezzo di asset
      double dt = T/steps; //dimensione dell'intervallino temporale

      for(int i = 0; i < steps; i++){
         Z = rnd.Gauss(0, 1); //variabile gaussiana
         S *= exp((r - 0.5*pow(sigma, 2)) * dt + sigma * Z * sqrt(dt)); //aggiornamento del prezzzo nel passo i-esimo
      }

      return S;
   }else{
      cerr << "Errore, selezionare una tra le opzioni disponibili." << endl;
      return 0;
   }   

}

//funzione che calcola o il call-option o il put-option

double Pay_Out(double ST, char ch){

   if(ch == 'c'){
      return exp(-r * T) * max(0.0, ST - K); // calcolo del call-option
   }else if(ch == 'p'){
      return exp(-r * T) * max(0.0, K - ST); //calcolo del put-option
   }else{
      cerr << "Errore, scegliere una tra le opzioni disponibili." << endl;
      return 0; 
   }
}

//funzione che calcola l'errore statistico progressivo

double error(double av, double av2, int index){
   if(index == 0) return 0;
   else return sqrt((av2 - pow(av, 2))/index);
}

//funzione che aggiorna e modifica i vector dei valori medi dei risultati e degli errori

void update_averages(vector <double> &avg, vector <double> &avg_sqrd, vector <double> &err, vector <double> sum_block, vector <double> sum_block_sqrd){

   for(int i = 0; i < int(avg.size()); i++){
      avg[i] = 0; //inizializzazione dei vettori utilizzati
      avg_sqrd[i] = 0;

      if(i == 0){
         avg[i] = sum_block[i];
         avg_sqrd[i] = sum_block_sqrd[i];
      }else{
         avg[i] = (avg[i-1] * i + sum_block[i])/(i+1); //aggiornamento della media progressiva
         avg_sqrd[i] = (avg_sqrd[i-1] * i + sum_block_sqrd[i])/(i+1); //aggiornamento della media del quadrato progressiva
      }

      err[i] = error(avg[i], avg_sqrd[i], i); //aggiornamento dell'errore mediante funzione error
   }
}

//funzione che scrive su file i risultati contenuti nei vector del valor medio e dell'errore

void Write_On_File(const vector <double> &avg, const vector <double> &err, string filename){

   ofstream output(filename); 
   if(output.is_open()){
      for(int i = 0; i < int(avg.size()); i++){
         output << avg[i] << "  " << err[i] << endl;
      }
   }

   output.close();
}

//funzione che aggiorna i valori delle medie per ogni blocco chiamando sia il metodo diretto che il metodo discreto di entrambi i tipi di prezzo

void compute_sum_block(Random &rnd, vector <double> &sum_block, vector <double> &sum_block_sqrd, int par1, char par2, int num){
      
   double sum; 
   double S;
   for(int i = 0; i < int(sum_block.size()); i++){

      sum = 0.0;

      for(int j = 0; j < num; j++){
         
         S = S_T(rnd, par1); //chiama la funzione S_T indicando che tipo di opzione eseguire (metodo diretto o discreto)
         sum += Pay_Out(S, par2); //aggiorna la variabile somma con la funzione Pay_out passando il parametro che indica se effettuare il call-option o il put-option
      }

      sum_block[i] = sum/num;
      sum_block_sqrd[i] = pow(sum_block[i], 2);
   }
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

   //parametri del data blocking

   int M = 100000;
   int N = 100;
   int L = M/N;

   vector <double> sum_block(N), sum_block_sqrd(N); //definizione dei vettori per la media in ogni blocco
   vector <double> prog_avg(N), prog_avg_sqrd(N), err_prog(N); //definizione dei vettori per la media e l'errore in funzione del numero di blocchi

   //Call option con metodo diretto

   compute_sum_block(rnd, sum_block, sum_block_sqrd, 1, 'c', L);   

   update_averages(prog_avg, prog_avg_sqrd, err_prog, sum_block, sum_block_sqrd);

   Write_On_File(prog_avg, err_prog, "Callout_direct.dat");

   //Call option con metodo discreto

   compute_sum_block(rnd, sum_block, sum_block_sqrd, 2, 'c', L);

   update_averages(prog_avg, prog_avg_sqrd, err_prog, sum_block, sum_block_sqrd);

   Write_On_File(prog_avg, err_prog, "Callout_discrete.dat");

   //Put option con metodo diretto

   compute_sum_block(rnd, sum_block, sum_block_sqrd, 1, 'p', L);

   update_averages(prog_avg, prog_avg_sqrd, err_prog, sum_block, sum_block_sqrd);

   Write_On_File(prog_avg, err_prog, "Put_direct.dat");

   //Put option con metodo discreto

   compute_sum_block(rnd, sum_block, sum_block_sqrd, 2, 'p', L);

   update_averages(prog_avg, prog_avg_sqrd, err_prog, sum_block, sum_block_sqrd);

   Write_On_File(prog_avg, err_prog, "Put_discrete.dat");

   rnd.SaveSeed();
   return 0;
}
