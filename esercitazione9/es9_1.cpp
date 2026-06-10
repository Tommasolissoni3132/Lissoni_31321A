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
#include <algorithm>
#include <numeric>
#include "random.h"

using namespace std;

struct City{
   double x, y; //coordinate della città
};

struct Individual{
   vector <int> path; //vettore che descrive il percorso fatto dal viaggiatore ad esempio [1, 3, 33, 14, ...]
   double fitness;   //lunghezza del percorsos
};

double distance(const City & a, const City & b){ //funzione che calcola la distanza tra due città
 
   return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));

}

double path_lenght(const vector<int> & path, const vector <City> & cities){ //funzione che calcola la lunghezza totale del percorso fatto

   double L = 0.0;
   int N = path.size();

   for(int i = 0; i < N; i++){
      
      L += distance(cities[path[i]], cities[path[(i+1)%N]]); //sfrutta la funzione distance per calcolare la distanza tra due città consecutive
   }

   return L; 

}

bool check(const vector<int> & path){ //funzione di check per mantenere intatte le condizioni richieste dal problema
   
   int N = path.size();
   if(path[0] != 0) return false; //check per fissare la prima città in comune ad ogni viaggiatore

   vector <int> test = path; //utilizzo di un vettore di testo per non modificare il vettore del percorso

   sort(test.begin(), test.end()); //sorting del vettore di test

   for(int i = 0; i < N; i++){
      if(test[i] != i) return false; //check per vedere se il vettore di test è ordinato in modo sbagliato
   }

   return true;
}

vector<City> map_on_circle(int N, Random & rnd){ //funzione che genera N città lungo un cerchio

   vector <City> cities(N); //vettore delle città
   double theta; //angolo del cerchio

   ofstream circle("circle.dat");

   for(int i = 0; i < N; i++){
      
      theta = rnd.Rannyu()*2.0*M_PI; //generazione casuale dell'angolo

      cities[i].x = cos(theta); //definizione delle coordinate della città
      cities[i].y = sin(theta);

      circle << cities[i].x << " " << cities[i].y << endl; //stampa delle città
   }

   circle.close();

   return cities;

}

vector <City> map_in_square(int N, Random & rnd){ //funzione che genera N città dentro un quadrato

   vector <City> cities(N); //vettore delle città 

   ofstream square("square.dat");

   for(int i = 0; i < N; i++){
      cities[i].x = rnd.Rannyu(); //definizione delle città nel quadrato
      cities[i].y = rnd.Rannyu();
      square << cities[i].x << " " << cities[i].y << endl; //stampa delle coordinate delle città
   }

   square.close();

   return cities;
}

vector <Individual> initialize_population(int pop_size, int N, const vector <City> & cities){ //inizializzazione di un vettore di viaggiatori

   vector <Individual> pop(pop_size); 
   vector <int> base(N); 

   iota(base.begin(), base.end(), 0); //riempie il vettore di interi che rappresenta un percorso in modo ordinato da 0 a N

   for(int i=0; i < pop_size; i++){

      vector <int> path = base; //fissa un vettore path come il vettore base

      random_shuffle(path.begin() + 1, path.end()); //mischia randomicamente i valori nel vettore path tranne il primo valore 

      pop[i].path = path; //assegna all'i-esimo viaggiatore il percorso mischiato randomicamente
      pop[i].fitness = path_lenght(path, cities); //calcola la lunghezza del percorso per l'i-esimo viaggiatore

      if(!check(path)){ //check che tutto sia effettivamente ordinato correttamente e che la prima città sia rimasta non toccata
         cerr << "Error! The individual is wrongly sorted or the first city has changed!" << endl;
         exit(1); 
      }
   }

   return pop;
}

void sort_population(vector <Individual> & pop){ //dato il vettore popolazione, questa funzione lo ordina in base al valore della lunghezza del percorso

   sort(pop.begin(), pop.end(), [](const Individual & a, const Individual & b){return a.fitness < b.fitness;});
}
 
int selection(int pop_size, double p, Random & rnd){ //dato un intero p, questa funzione genera un valore di selezione utilizzato nel crossover

   return int(pop_size * pow(rnd.Rannyu(), p));
}

void pair_permutation(vector<int> & path, Random & rnd){ //funzione di pair permutation
   
   int N = path.size();

   int i = rnd.Rannyu(1, N-1); //prende randomicamente tra 1 e N-1 due indici per scambiare i valori
   int j = rnd.Rannyu(1, N-1);

   while(j == i) j = rnd.Rannyu(1, N-1); //controllo per selezionare un secondo indice diverso dal primo

   swap(path[i], path[j]); //scambio dei percorsi

}

void inversion(vector<int>& path, Random& rnd){ //funzione di inversione

   int N = path.size();

   int start = rnd.Rannyu(1, N-2); //prende un indice tra il primo e N-2

   int end = rnd.Rannyu(start+1, N-1);

   reverse(path.begin()+start, path.begin()+end+1); //inverte il vettore a partire dall'indice start fino all'indice end
}

void shift(vector<int>& path, Random & rnd){ //funzione di shift

    int N = path.size();

    int m = rnd.Rannyu(1, N/2); //prende un indice tra il primo e la metà del vettore di path

    rotate(path.begin()+1, path.begin()+1+m, path.end()); //prende le m città contigue e le permuta con le restanti
}

void block_permutation(vector<int>& path, Random & rnd){ //funzione che fa la permutazione a blocchi

    int N = path.size();

    int m = rnd.Rannyu(1, N/4); 

    int start1 = rnd.Rannyu(1, N-2*m);
    int start2 = start1 + m;

    for(int i=0; i<m; i++) {
        swap(path[start1+i], path[start2+i]);
    }
}

pair <vector<int>,vector<int>> crossover(const vector<int> & p1, const vector <int> & p2, Random & rnd){ //funzione di crossover per determinare path figli a partire da un path genitore

   int N = p1.size();

   int cut = rnd.Rannyu(1, N-2); //indice di cut che va da 1 a N-2

   vector <int> child1(N, -1); //due vettori figli per il percorso
   vector <int> child2(N, -1);

   for(int i=0; i < cut; i++){
      
      child1[i] = p1[i]; //inizializzazione dei vettori figli
      child2[i] = p2[i];
   }

   int idx1 = cut; //indici di cut per i due vettori figli
   int idx2 = cut;

   for(int i = 0; i < N; i++){
      //scambio delle code fissando i primi valori dei due vettori genitori 
      if(find(child1.begin(), child1.begin() + cut, p2[i]) == child1.begin() + cut){
         
         child1[idx1++] = p2[i]; 
      }

      if(find(child2.begin(), child2.begin() + cut, p1[i]) == child2.begin() + cut){

         child2[idx2++] = p1[i];
      }
   }

   return {child1, child2};
}

void evolve(const vector <City> & cities, string label, Random & rnd){ //funzione di evoluzione
   
   int N = cities.size(); 

   //numero di generazioni e numero totale di viaggiatori
   int generations = 5000;
   int pop_size = 500;

   double pcross = 0.8; //probabilità di chiamata del crossover

   vector <Individual> pop = initialize_population(pop_size, N, cities); //inizializzazione della popolazione

   ofstream evol("evolution_" + label + ".dat");

   for(int gen = 0; gen < generations; gen++){ 
      
      sort_population(pop); //sort della popolazione dopo l'inizializzazione

      double best = pop[0].fitness; //minor lunghezza del percorso

      double avg = 0.0;

      for(int i = 0; i < pop_size/2; i++) avg += pop[i].fitness; //calcolo del valor medio con il data blocking del miglior path possibile

      avg /= pop_size/2;

      evol << gen << " " << best << " " << avg << endl;

      vector <Individual> newpop; //evoluzione delle popolazioni

      while(int(newpop.size()) < pop_size){

         int i1 = selection(pop_size, 3.0, rnd); //selezione degli indici per la creazione dei figli con crossover con p = 3
         int i2 = selection(pop_size, 3.0, rnd);

         vector <int> child1 = pop[i1].path;
         vector <int> child2 = pop[i2].path;

         if(rnd.Rannyu() < pcross){

            auto sons = crossover(child1, child2, rnd); //crossover che genera 2 figli a partire da 2 vettori genitori selezionati casualmente

            child1 = sons.first;
            child2 = sons.second;
         }

         //applicazione di tutte le permutazioni con una probabilità minore del 10% per ogni vettore figlio

         if(rnd.Rannyu() < 0.1) pair_permutation(child1, rnd);
         if(rnd.Rannyu() < 0.1) pair_permutation(child2, rnd);
         if(rnd.Rannyu() < 0.1) inversion(child1, rnd);
         if(rnd.Rannyu() < 0.1) inversion(child2, rnd);
         if(rnd.Rannyu() < 0.1) shift(child1, rnd);
         if(rnd.Rannyu() < 0.1) shift(child2, rnd);
         if(rnd.Rannyu() < 0.1) block_permutation(child1, rnd);
         if(rnd.Rannyu() < 0.1) block_permutation(child2, rnd);

         if(!check(child1) || !check(child2)){ //check dei vettori figli
            
            cerr << "Error in the permutation" << endl;
            exit(1);

         }

         newpop.push_back({child1, path_lenght(child1, cities)}); 

         newpop.push_back({child2, path_lenght(child2, cities)});
      }

      pop = newpop; //aggiornamento del vettore population
   }

   evol.close();

   sort_population(pop); //sorting del vettore popolazione finale

   //stampa dei best path e delle coordinate delle città

   ofstream bestfile("bestpath_" + label + ".dat");

   for(auto p : pop[0].path){
      bestfile << cities[p].x << " " << cities[p].y << endl;
   }

   bestfile << cities[pop[0].path[0]].x << " " << cities[pop[0].path[0]].y << endl;

   bestfile.close();

   ofstream cityfile("cities_" + label + ".dat");

   for(auto c : cities){
      cityfile << c.x << " " << c.y << endl;
   }

   cout << label << " best lenght = " << pop[0].fitness << endl;
   cityfile.close();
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

   int N = 34;

   //generazione delle popolazioni e delle città

   auto circle = map_on_circle(N, rnd);

   auto square = map_in_square(N, rnd);

   //evoluzioni su cerchio e quadrato

   evolve(circle, "circle", rnd);

   evolve(square, "square", rnd);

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
