/****************************************************************
*****************************************************************
    _/    _/  _/_/_/  _/       Numerical Simulation Laboratory
   _/_/  _/ _/       _/       Physics Department
  _/  _/_/    _/    _/       Universita' degli Studi di Milano
 _/    _/       _/ _/       Prof. D.E. Galli
_/    _/  _/_/_/  _/_/_/_/ email: Davide.Galli@unimi.it
*****************************************************************
*****************************************************************/

#include <mpi.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <cmath>
#include <string>

#include "random.h"

using namespace std;

struct City{
   double x, y; 
};

struct Individual{
   vector<int> path;
   double fitness;
};

double distance(const City& a, const City& b){
   return sqrt(pow(a.x - b.x,2) + pow(a.y - b.y,2));
}

double path_length(const vector<int>& path, const vector<City>& cities){

   double L = 0.0;
   int N = path.size();

   for(int i=0; i<N; i++){
      L += distance(cities[path[i]], cities[path[(i+1)%N]]);
   }
      

   return L;
}

bool check(const vector<int>& path){

   if(path[0] != 0) return false;

   vector<int> test = path;

   sort(test.begin(), test.end());

   for(int i=0; i<(int)test.size(); i++)
      if(test[i] != i) return false;

   return true;
}

vector<City> load_italy(){

   vector<City> cities;

   ifstream italy_cities("cap_prov_ita.dat");
   
   double lat_, long_;

   while(italy_cities >> lat_ >> long_){

      City c;
      
      c.x = lat_;
      c.y = long_;
      
      cities.push_back(c);
   }

   italy_cities.close();

   return cities;
}

vector<Individual> initialize_population(int pop_size, int N, const vector<City>& cities){

   vector<Individual> pop(pop_size);

   vector<int> base(N);

   iota(base.begin(), base.end(), 0);

   for(int i=0; i<pop_size; i++){

      vector<int> path = base;

      random_shuffle(path.begin()+1, path.end());

      pop[i].path = path;
      pop[i].fitness = path_length(path, cities);
   }

   return pop;
}

void sort_population(vector<Individual>& pop){

   sort(pop.begin(), pop.end(), [](const Individual& a, const Individual& b){ return a.fitness < b.fitness; });
}

int selection(int pop_size, double p, Random& rnd){

   return int(pop_size * pow(rnd.Rannyu(), p));
}

void pair_permutation(vector<int>& path, Random& rnd){

   int N = path.size();

   int i = rnd.Rannyu(1, N-1);
   int j = rnd.Rannyu(1, N-1);

   while(j==i) j = rnd.Rannyu(1, N-1);

   swap(path[i], path[j]);
}

void inversion(vector<int>& path, Random& rnd){

   int N = path.size();

   int start = rnd.Rannyu(1, N-2);
   int end = rnd.Rannyu(start+1, N-1);

   reverse(path.begin()+start, path.begin()+end+1);
}

pair<vector<int>,vector<int>> crossover(const vector<int>& p1, const vector<int>& p2, Random& rnd){

   int N = p1.size();

   int cut = rnd.Rannyu(1, N-2);

   vector<int> child1(N,-1);
   vector<int> child2(N,-1);

   for(int i=0; i<cut; i++){

      child1[i] = p1[i];
      child2[i] = p2[i];

   }

   int idx1 = cut;
   int idx2 = cut;

   for(int i=0; i<N; i++){

        if(find(child1.begin(), child1.begin()+cut, p2[i]) == child1.begin()+cut){

         child1[idx1++] = p2[i];

        }

        if(find(child2.begin(), child2.begin()+cut, p1[i]) == child2.begin()+cut){

         child2[idx2++] = p1[i];

        }
   }

   return {child1, child2};
}
 
int main (int argc, char *argv[]){

   MPI_Init(&argc, &argv);

   int size, rank;

   MPI_Comm_size(MPI_COMM_WORLD, &size);
   MPI_Comm_rank(MPI_COMM_WORLD, &rank);

   Random rnd;

   int seed[4];

   seed[0] = 1 + rank;
   seed[1] = 2 + rank;
   seed[2] = 3 + rank;
   seed[3] = 4 + rank;

   rnd.SetRandom(seed, rank+1, rank+2);

   vector<City> cities = load_italy();

   unsigned int Ncities = cities.size();

   int generations = 5000;
   int pop_size    = 500;

   int Nmigr = 100;

   double pcross = 0.8;

   vector<Individual> pop = initialize_population(pop_size, Ncities, cities);

   ofstream evol("evolution_rank_" + to_string(rank) + ".txt");

   for(int gen=0; gen<generations; gen++){

      sort_population(pop);

      evol << gen << " " << pop[0].fitness << endl;

      vector<Individual> newpop;

      while((int)newpop.size() < pop_size){

            int i1 = selection(pop_size,3.0,rnd);
            int i2 = selection(pop_size,3.0,rnd);

            vector<int> child1 = pop[i1].path;
            vector<int> child2 = pop[i2].path;

            if(rnd.Rannyu() < pcross){

               auto sons = crossover(child1, child2, rnd);

               child1 = sons.first;
               child2 = sons.second;
            }

            if(rnd.Rannyu()<0.1) pair_permutation(child1,rnd);
            if(rnd.Rannyu()<0.1) pair_permutation(child2,rnd);

            if(rnd.Rannyu()<0.1) inversion(child1,rnd);
            if(rnd.Rannyu()<0.1) inversion(child2,rnd);

            newpop.push_back({child1, path_length(child1,cities)});

            newpop.push_back({child2, path_length(child2,cities)});
        }

        pop = newpop;

        if(gen % Nmigr == 0 && gen != 0){

            sort_population(pop);

            int partner;

            vector<int> partners(size);

            if(rank == 0){

               vector <int> shuffled(size);

               iota(shuffled.begin(), shuffled.end(), 0);

               random_shuffle(shuffled.begin(), shuffled.end());

               iota(partners.begin(), partners.end(), 0);

               // crea coppie reciproche
               for(int i=0; i<size-1; i+=2){

                  int a = shuffled[i];
                  int b = shuffled[i+1];

                  partners[a] = b;
                  partners[b] = a;
               }

               // se size dispari
               if(size % 2 != 0){

                  int last = shuffled[size-1];

                  partners[last] = last;
               }
         }

         MPI_Bcast(partners.data(), size, MPI_INT, 0, MPI_COMM_WORLD);

         partner = partners[rank];

         vector<int> send_path = pop[0].path;
         vector<int> recv_path(Ncities);

         MPI_Status stat;

         MPI_Sendrecv(send_path.data(), Ncities, MPI_INT, partner, 0, recv_path.data(), Ncities, MPI_INT, partner, 0, MPI_COMM_WORLD, &stat);

         Individual migrant;

         migrant.path = recv_path;
         migrant.fitness = path_length(recv_path,cities);

         sort_population(pop);

         pop[pop_size-1] = migrant;
      }
   }

   evol.close();

   sort_population(pop);

   ofstream bestfile("bestpath_rank_" + to_string(rank) + ".txt");

   for(auto p : pop[0].path){

      bestfile << cities[p].x << " " << cities[p].y << endl;
    
   }

   bestfile << cities[pop[0].path[0]].x << " " << cities[pop[0].path[0]].y << endl;

   bestfile.close();

   MPI_Finalize();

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
