#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <vector>
#include "random.h"

using namespace std;

double f(double x, double y){ //funzione del modello
    return sin(pow(x, 2) + pow(y, 2));
}

double der_tanh(double x){ //derivata della funzione di training
    return 1.0 - pow(tanh(x), 2);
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

    int N_train = 2000;
    int epochs = 5000;
    double learning_rate = 0.005;

    int neurons = 20;

    //vettori utilizzati per il training del modello per i punti nello spazio 3D

    vector<double> x_train(N_train);
    vector<double> y_train(N_train);
    vector<double> z_train(N_train);

    //inizializzazione dei tre vettori

    for(int i = 0; i < N_train; i++){
        
        x_train[i] = rnd.Rannyu(-1.5, 1.5);
        y_train[i] = rnd.Rannyu(-1.5, 1.5);

        z_train[i] = f(x_train[i], y_train[i]); 
    }

    //vettori d'appoggio per i parametri della rete neurale

    vector<vector<double>> w1(neurons, vector<double>(2));

    vector<double> b1(neurons);

    vector<double> w2(neurons);

    double b2 = 0.0;

    //inizializzazione dei vettori dei parametri

    for(int i = 0; i < neurons; i++){
        
        for(int j = 0; j < 2; j++){
            w1[i][j] = rnd.Rannyu(-1.0, 1.0);
        }

        b1[i] = rnd.Rannyu(-1.0, 1.0);
        w2[i] = rnd.Rannyu(-1.0, 1.0);
    }

    ofstream loss_epochs("loss_vs_epochs_2D.dat");

    //inizio del training

    for(int epoch = 0; epoch < epochs; epoch++) {

        double total_loss = 0.0;

        for(int n = 0; n < N_train; n++) {

            double x = x_train[n];
            double y = y_train[n];

            double z_true = z_train[n];

            vector<double> z(neurons);
            vector<double> h(neurons);

            for(int i = 0; i < neurons; i++) {

                z[i] = w1[i][0]*x + w1[i][1]*y + b1[i]; //costruzione della predizione del modello con i vettori dei parametri

                h[i] = tanh(z[i]); //funzione di training  per la predizione del modello
            }

            double z_pred = b2;

            for(int i = 0; i < neurons; i++) {

                z_pred += w2[i]*h[i]; //costruzione dell'effettivo valore di predizione del modello
            }

            double error = z_pred - z_true; //errore rispetto al modello

            total_loss += pow(error, 2); //definizione della total loss

            double delta = 2.0 * error;

            vector<double> grad_w2(neurons);

            double grad_b2 = delta;

            vector<vector<double>> grad_w1(neurons, vector<double>(2)); //definizione dei vettori dei gradienti dei parametri per lo sviluppo del modello della rete neurale

            vector<double> grad_b1(neurons);

            //inizializzazione dei vettori gradiente

            for(int i = 0; i < neurons; i++) {
                
                grad_w2[i] = delta * h[i];

                double delta_h = delta * w2[i] * der_tanh(z[i]);

                grad_w1[i][0] = delta_h * x;
                grad_w1[i][1] = delta_h * y;

                grad_b1[i] = delta_h;
            }

            b2 -= learning_rate * grad_b2;

            //evoluzione dei vettori dei parametri sfruttando il learning_rate e i vettori dei gradienti

            for(int i = 0; i < neurons; i++) {
                
                w2[i] -= learning_rate * grad_w2[i];

                w1[i][0] -= learning_rate * grad_w1[i][0];

                w1[i][1] -= learning_rate * grad_w1[i][1];

                b1[i] -= learning_rate * grad_b1[i];
            }
        }
        
        total_loss /= N_train;

        loss_epochs << epoch << " " << total_loss << endl;
    }

    loss_epochs.close();

    ofstream prediciton("prediction.dat");

    //test per la costruzione di una predizione

    for(double x = -1.5; x <= 1.5; x += 0.05) {

        for(double y = -1.5; y <= 1.5; y+=0.05) {

            vector<double> h(neurons);

            for(int i = 0; i < neurons; i++) {

                double z = w1[i][0]*x + w1[i][1]*y + b1[i];

                h[i] = tanh(z);
            }

            double z_pred = b2;

            for(int i = 0; i < neurons; i++) {

                z_pred += w2[i]*h[i];
            }

            prediciton << x << " " << y << " " << z_pred << endl;
        }
    }

    prediciton.close();

    rnd.SaveSeed();
    return 0;
}