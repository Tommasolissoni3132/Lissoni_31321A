#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <vector>
#include "random.h"

using namespace std;

double f(double x){ //funzione del modello
    return 4.0 - 3.0 * x - 2.0 * pow(x, 2) + 3.0 * pow(x, 3);
}

double der_tanh(double x){ //derivata della funzione di training utilizzata, in tal caso la tangente iperbolica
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

    //definizione dei parametri della rete neurale
    int N_train = 500;
    int epochs = 5000;
    double learning_rate = 0.1;
    double sigma = 0.1;

    //numero di neuroni utilizzato
    int neurons = 20;

    //vettori utilizzati per il training
    vector<double> x_train(N_train);
    vector<double> y_train(N_train);

    ofstream loss_epochs("loss_vs_epochs.dat");
    ofstream plot_function("true_vs_trained.dat");
    
    //inizializzazione dei vettori di training
    for(int i = 0; i < N_train; i++){

        x_train[i] = rnd.Rannyu(-1.0, 1.0);
        y_train[i] = f(x_train[i]) + rnd.Gauss(0, sigma);

    }

    //vettori per i parametri della funzione del modello definiti in base al numero di neuroni
    vector<double> w1(neurons);
    vector<double> w2(neurons);
    vector<double> b1(neurons);

    double b2 = 0.0;

    //inizializzazione dei vettori per i parametri
    for(int i = 0; i < neurons; i++){
        w1[i] = rnd.Rannyu(-1.0, 1.0);
        w2[i] = rnd.Rannyu(-1.0, 1.0);
        b1[i] = rnd.Rannyu(-1.0, 1.0);
    }

    //training 

    for(int epoch = 0; epoch < epochs; epoch++){
        
        double total_loss = 0.0; //variabile della loss

        for(int n = 0; n < N_train; n++) {

            double x = x_train[n]; //variabili d'appoggio
            double y = y_train[n];

            vector<double> hidden(neurons); //vettori d'appoggio per la definizione dei parametri
            vector<double> z(neurons);

            for(int i = 0; i < neurons; i++){

                z[i] = w1[i]*x + b1[i]; //utilizzo di un modello lineare per generare i punti

                hidden[i] = tanh(z[i]); //definizione dei punti attraverso la funzione di training 
            }

            double y_pred = b2;

            for(int i = 0; i < neurons; i++){

                y_pred += w2[i]*hidden[i]; //aggiornamento della predizione sfruttando i punti generati con la funzione di training
            }

            double error = y_pred - y; //definizione dell'errore

            total_loss += error*error; //definizione della total loss

            vector<double> grad_w2(neurons);        
            vector<double> grad_w1(neurons); //inizializzazione dei vettori gradienti dei parametri
            vector<double> grad_b1(neurons);

            for(int i = 0; i < neurons; i++){

                grad_w2[i] = 2.0 * error * hidden[i]; //inizializzazione dei vettori gradienti dei parametri

                double delta = 2.0 * error * w2[i] * der_tanh(z[i]);

                grad_w1[i] = delta * x;

                grad_b1[i] = delta;

            }

            double grad_b2 = 2.0 * error; 

            for(int i = 0; i < neurons; i++) {

                w2[i] -= learning_rate * grad_w2[i]; //aggiornamento del vettore dei parametri
                
                w1[i] -= learning_rate * grad_w1[i];

                b1[i] -= learning_rate * grad_b1[i];
            }

            b2 -= learning_rate * grad_b2;
        }

        total_loss /= N_train;

        loss_epochs << epoch << " " << total_loss << endl;

    }
    
    loss_epochs.close();

    //test per l'utilizzo del modello di rete neurale

    for(double x = -1.5; x < 1.8; x += 0.1) {

        vector<double> hidden(neurons);

        for(int i = 0; i < neurons; i++) {

            hidden[i] = tanh(w1[i]*x + b1[i]);
        }

        double y_pred = b2;

        for(int i = 0; i < neurons; i++) {

            y_pred += w2[i]*hidden[i];
        }

        double y_true = f(x);

        plot_function << x << " " << y_true << " " << y_pred << endl; 

    }

    plot_function.close();

    rnd.SaveSeed();
    return 0;
}