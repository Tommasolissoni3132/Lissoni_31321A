#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include "random.h"

using namespace std;

//funzione che calcola l'incertezza statistica dati due vettori

double error(double * av, double * av2, int index){
    if(index == 0){
        return 0;
    }else{
        return sqrt((av2[index] - pow(av[index], 2))/index); //espressione dell'incertezza statistica
    }
}

//funzione che dati in ingresso un vettore di dati e i relativi errori, li scrive in un file

void Write_On_File(double * vector, double * err, int size, string nameFile){

    ofstream file(nameFile);

    if(file.is_open()){
        for(int i = 0; i < size; i++){ //ciclo su tutti i valori contenuti nell'array
            file << vector[i] << "  " << err[i] << endl; //stampa su file in due colonne i dati e gli errori
        }
    }else cerr << "Problem: unable to open the output file" << endl;
    file.close();
}

//funzione che aggiorna i valori della media, della media del quadrato e dell'errore

void update_averages(double * average, double * average_sqrd, double * error_vec, double * sum_block, double * sum_block_sqrd, int size){
    
    for(int i = 0; i < size; i++){

        average[i] = 0; //inizializza l'array della media e della media del quadrato
        average_sqrd[i] = 0;

        if(i == 0){
            average[i] = sum_block[i];
            average_sqrd[i] = sum_block_sqrd[i];
        }else{
            average[i] = (average[i-1] * i + sum_block[i])/(i+1); //calcolo della media progressiva dei valori in sum_block
            average_sqrd[i] = (average_sqrd[i-1] * i + sum_block_sqrd[i])/(i+1); //calcolo della media al quadrato progressiva
        }

        error_vec[i] = error(average, average_sqrd, i); //calcolo dell'errore
   }
}

//funzione che calcola il valore del chi quadrato

double chi_squared(Random &rand, int n, int M){

    double exp = (double)n/M;

    double s = 0;
       
    for(int i = 0; i < M; i++){

        int count[M] = {0}; //vettore che per ogni sottointervallo di [0,1] conta i numeri presenti in tale sottointervallo
    
        for(int j  = 0; j < n; j++){
            
            double x = rand.Rannyu();

            int bin = int(x*M); //indice del bin

            if(bin == M) bin = M-1; //condizione di controllo 

            count[bin]++; //aggiorna il valore del contatore per ogni bin dell'istogramma
        }

        s = 0.0;

        for(int i = 0; i < M; i++){
            double diff = count[i] - exp; 
            s += diff*diff/exp; //calcolo esplicito del valore del chi quadrato
        }
    }

    return s;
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
   }else cerr << "PROBLEM: Unable to open seed.in" << endl;

   //es 1_1.1 calcolo del valor medio di una variabile distribuita uniformemente tra 0 e 1 con annessa incertezza statistica

   int M = 100000; //numero totale di lanci
   int N = 100; // numero di blocchi

   int L = int(M/N); // numero di lanci per blocco

   double sum_block[N]; // vettore delle medie per ogni blocco
   double sum_block_sqrd[N]; // vettore delle medie al quadrato per ogni blocco
   double average[N]; // vettore della media in funzione del numero di blocchi
   double average_sqrd[N]; // vettore della media al quadrato in numero di blocchi
   double error_avg[N]; // vettore dell'errore in funzione del numero di blocchi

   double sum; // contatore

   for(int i = 0; i < N; i++){

        sum = 0;

        for(int j = 0; j < L; j++){
            sum += rnd.Rannyu(); //aggiorna il contatore con un valore casuale tra 0 e 1
        }

        sum_block[i] = sum/L; //calcolo della media per blocco
        sum_block_sqrd[i] = pow(sum_block[i], 2); //calcolo della media al quadrato
   }

   update_averages(average, average_sqrd, error_avg, sum_block, sum_block_sqrd, N); //aggiornamento dei vettori in funzione del numero di blocchi

   Write_On_File(average, error_avg, N, "average.dat"); // scrittura su un file dei risultati

   //es1_1.2 calcolo della deviazione standard del valore calcolato in es1_1.1 con annessa incertezza statistica

   //si possono riutilizzare gli stessi array per es1_1.1 in quanto i dati contenuti in essi sono stati salvati su file

   for(int i = 0; i < N; i++){

        sum = 0;

        for(int j = 0; j < L; j++){

            sum += pow((rnd.Rannyu() - 0.5), 2); //calcolo della deviazione standard
        }

        sum_block[i] = sum/L; //calcolo della media per blocco della deviazione standard
        sum_block_sqrd[i] = pow(sum_block[i], 2); //calcolo della media al quadrato
   }

   update_averages(average, average_sqrd, error_avg, sum_block, sum_block_sqrd, N); //aggiornamento dei vettori in funzione del numero di blocchi

   Write_On_File(average, error_avg, N, "dev_std.dat"); //scrittura su file dei risultati

   //es1_1.3 calcolo del chi-quadro per la verifica dell'uniformità della distribuzione dei numeri pseudo-casuali

   M = 100; //numero di calcoli del chi quadrato

   int n = 10000; //numero di numeri casuali generati tra 0 e 1

   double chi_sqrd[M]; // vettore del chi quadrato

   for(int i = 0; i < M; i++){

        chi_sqrd[i] = chi_squared(rnd, n, M); //calcolo del chi quadrato

   }

   double err_chi[M] = {0.0}; //vettore nullo di appoggio

   Write_On_File(chi_sqrd, err_chi, M, "chi_squared.dat"); //scrittura su file del valore calcolato sul chi quadrato

   rnd.SaveSeed();
   return 0;
}