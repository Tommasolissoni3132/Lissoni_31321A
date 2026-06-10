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
#include "system.h"

using namespace std;

int main (int argc, char *argv[]){

  //int nconf = 1;
  //ofstream fout("../OUTPUT/U_N_inst.dat");

  System SYS;
  SYS.initialize();
  SYS.initialize_properties();

  SYS.block_reset(0);

  int n_therm = 1000; //steps for the thermalization

  for(int i=0; i < n_therm; i++) SYS.step(); //thermalization

  for(int i=0; i < SYS.get_nbl(); i++){ //loop over blocks
    for(int j=0; j < SYS.get_nsteps(); j++){ //loop over steps in a block
      SYS.step();
      SYS.measure();
          /*if(j%100 == 0){
            SYS.write_XYZ(nconf); //Write actual configuration in XYZ format //Commented to avoid "filesystem full"! 
            nconf++;
          }*/
      //fout << SYS.get_measurement(SYS.get_penergy_index()) << endl; //print the instant potential energy per particle
    }
    SYS.averages(i+1);
    SYS.block_reset(i+1);
  }
      
  SYS.finalize();
  //fout.close();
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
