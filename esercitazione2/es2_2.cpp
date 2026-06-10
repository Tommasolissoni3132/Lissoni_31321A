#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include "random.h"

using namespace std;

//funzione che calcola l'errore statistico

double error(double av, double av2, int index){
    if(index == 0) return 0;
    else return sqrt((av2 - pow(av, 2))/index);
}

//funzione che aggiorna gli array di media e degli errori statistici del random walk

void update_averages(double * av, double * av_sqrd, double * err, double * sum_prog, double * sum_prog_sqrd, int size, ofstream &output){

    for(int i = 0; i < size; i++){
        av[i] = 0; //inizializzazione degli array di media e media del quadrato
        av_sqrd[i] = 0;

        if(i == 0){
            av[i] = sum_prog[i];
            av_sqrd[i] = sum_prog_sqrd[i];
        }else{
            av[i] = (av[i-1] * i + sum_prog[i])/(i+1); //aggiornamento del valore della media in funzione del numero di blocchi
            av_sqrd[i] = (av_sqrd[i-1]*i + sum_prog_sqrd[i])/(i+1); //aggiornamento del valore della media del quadrato in funzione del numero di blocchi
        }

        err[i] = error(av[i], av_sqrd[i], i); //aggiornamento degli errori in funzione del numero di blocchi

    }

    output << sqrt(av[size-1]) << "  " << 0.5*err[size-1]/sqrt(av[size-1]) << endl; //stampa dei valori della media e dell'errore statistico per il random walk
}

//funzione che calcola il valore di r^2 del random walk cubico e del random walk continuo

double Random_Walk(int size, Random &rnd, int i, int type){
            
    double sum = 0.0; //contatore per r^2
    double x, y, z; //valore che assumono le variabili x, y e z
    int direction; //direzione del passo

    double cos_theta, phi, sin_theta; //valore dell'angolo 

    if(type == 1){
        
        for(int k = 0; k < size; k++){

        x = 0, y = 0, z = 0;

        for(int s = 0; s <= i; s++){

                direction = int(rnd.Rannyu(0.0, 6.0)); //scelta casuale delle 6 direzioni possibili(+x, -x, +y, -y, +z, -z)

                //aggiornamento delle coordinate in base alla direzione casuale 

                if(direction == 0) x++;
                if(direction == 1) x--;
                if(direction == 2) y++;
                if(direction == 3) y--;
                if(direction == 4) z++;
                if(direction == 5) z--;

            }

            sum += pow(x, 2) + pow(y, 2) + pow(z, 2); //calcolo di r^2
        }

    }else if(type == 2){
        
        for(int k = 0; k < size; k++){

            x = 0, y = 0, z = 0;

            for(int s = 0; s <= i; s++){

                phi = 2*M_PI*rnd.Rannyu(); //angolo (pseudo) casuale tra 0 e 2pi
                cos_theta = 1-2*rnd.Rannyu(); //generazione diretta del cos(theta) per un angolo distribuito uniformemente tra 0 e pi 
                sin_theta = sqrt(1 - pow(cos_theta, 2)); //formula fondamentale della goniometria per il calcolo di sin_theta

                //aggiornamento del RW nel continuo considerando il passo a = 1, in tal caso la particella viene mappata su una sfera di raggio 1 per l'isotropia dello spazio

                x += sin_theta * cos(phi); 
                y += sin_theta * sin(phi);
                z += cos_theta;
            }

            sum += pow(x, 2) + pow(y, 2) + pow(z, 2); //calcolo di r^2
        }

    }
    else cerr << "Errore, inserire un valore adeguato." << endl;

    return sum; //ritorna il valore di r^2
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

   int M = 10000;
   int N = 100;
   int L = M/N;

   //simulazione del RW su reticolo cubico

   ofstream cubic("RW_cubic.dat");

   int steps = 100;

   double avg[N] = {0.0};
   double avg_sqrd[N] = {0.0};
   double error_prog[N] = {0.0};

   double sum_prog[N], sum_prog_sqrd[N];

   for(int i = 0; i < steps; i++){

    for(int j = 0; j < N; j++){

        sum_prog[j] = Random_Walk(L, rnd, i, 1)/L; //aggiornamento della media del blocco con RW sul reticolo cubico
        sum_prog_sqrd[j] = pow(sum_prog[j], 2);
    }

    if(i==0)   cubic << "0" << " " << "0" << endl; //il RW parte dalla coordinata (0, 0) 

    update_averages(avg, avg_sqrd, error_prog, sum_prog, sum_prog_sqrd, N, cubic); //aggiornamento dei valori di media e di errore in funzione del numero dei blocchi

   }

   cubic.close();

   //simulazione del RW nello spazio continuo

   ofstream cont("RW_continuum.dat");

   for(int i = 0; i < steps; i++){
    
    for(int j = 0; j < N; j++){
        sum_prog[j] = Random_Walk(L, rnd, i, 2)/L; //aggiornamento della media del blocco nello spazio continuo
        sum_prog_sqrd[j] = pow(sum_prog[j], 2);
    }

    if(i==0) cont << "0" << " " << "0" << endl;

    update_averages(avg, avg_sqrd, error_prog, sum_prog, sum_prog_sqrd, N, cont); //aggiornamento dei valori di media e di errore in funzione del numero di blocchi
   }

   cont.close();

   rnd.SaveSeed();
   return 0;
}