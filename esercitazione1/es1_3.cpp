#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <ctime>
#include <cstdlib>
#include "random.h"

using namespace std;

//funzione che simula il lancio di Nthr aghi sul piano

double Buffon(Random &rand, int Nthr, double l, double d){
    
    int Nhit = 0; //inizializzazione del contatore

    for(int i = 0; i < Nthr; i++){

        double y = rand.Rannyu(0.0, d/2); //genera un valore casuale della y del punto medio dell'ago

        double x, z; //variabili introdotte per il calcolo dell'angolo senza l'utilizzo di pigreco
        
        //variabili generate all'interno o sull circonferenza goniometrica
        do{
            x = rand.Rannyu(-1.0, 1.0);
            z = rand.Rannyu(-1.0, 1.0);
        }while(pow(x, 2) + pow(z, 2) > 1.0);

        double sin_theta = fabs(z) / sqrt(pow(x, 2) + pow(z, 2)); //calcolo del seno dell'angolo dell'ago usando la definizione in coordinate polari

        if(y <= l/2*sin_theta) Nhit++; //aggiorna il contatore solo quando l'ago interseca le linee orizzontali
    }
    
    if(Nhit == 0) return 0.0; //controllo eventuale

    return 2*l*Nthr / (d * Nhit); //ritorna il valore approssimato di pigreco
    
}

//funzione che calcola l'errore statistico 

double error(double * av, double *av2, int index){
    if(index == 0) return 0;
    else return sqrt((av2[index] - pow(av[index], 2))/index); //formula per il calcolo dell'errore statistico
}

//funzione che aggiorna i vettori delle medie e degli errori
void update_averages(double * average, double * average_sqrd, double * error_vec, double * sum_block, double * sum_block_sqrd, int size){
    
    for(int i = 0; i < size; i++){

        average[i] = 0;
        average_sqrd[i] = 0;

        if(i == 0){
            average[i] = sum_block[i];
            average_sqrd[i] = sum_block_sqrd[i];
        }else{
            average[i] = (average[i-1] * i + sum_block[i])/(i+1); //aggiornamento della media in funzione del numero di blocchi
            average_sqrd[i] = (average_sqrd[i-1] * i + sum_block_sqrd[i])/(i+1); //aggiornamento della media al quadrato
        }

        error_vec[i] = error(average, average_sqrd, i); //aggiornamento del vettore degli errori

   }
}

//funzione che scrive su un file in due colonne le medie e gli errori

void Write_On_File(double * vector, double * err, int size, string nameFile){

    ofstream file(nameFile);

    if(file.is_open()){
        for(int i = 0; i < size; i++){
            file << vector[i] << "  " << err[i] << endl;
        }
    }else cerr << "Problem: unable to open the output file" << endl;
    file.close();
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


   int M = 100000; //numero di lanci totali dell'ago

   int N = 100; //numero di blocchi
   
   int L = int(M/N); //numero di lanci per blocco

   double sum_block[N]; //media dei blocchi
   double sum_block_squared[N]; //media al quadrato dei blocchi

   double average_pi[N]; //media progressiva in funzione del numero di blocchi
   double average_sqrd[N]; //media al quadrato in funzione del numero di blocchi
   double error_pi[N]; //errore statistico in funzione del numero di blocchi

   double sum; //contatore

   for(int i = 0; i < N; i++){
        sum = 0;
        for(int j = 0; j < L; j++){
            sum += Buffon(rnd, L, 0.5, 1); //accumulo per il calcolo del valore di pigreco
        }

        sum_block[i] = sum/L; //media per ogni blocco del valore di pigreco
        sum_block_squared[i] = pow(sum_block[i], 2); //media al quadrato per ogni blocco
   }

   update_averages(average_pi, average_sqrd, error_pi, sum_block, sum_block_squared, N); //aggiornamento dei valori dei vettori delle medie e degli errori
   Write_On_File(average_pi, error_pi, N, "pi.dat"); //scrittura su un file dei risultati
 
   rnd.SaveSeed();
   return 0;
}