#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "neural_network.h"

// Neural Network structure
typedef struct {
    int inputNeurons;
    int hiddenNeurons;
    int outputNeurons;
    double **weights1;
    double **weights2;
} NN;

// Function to initialize neural network
NN* nn_init(int input, int hidden, int output) {
    NN* nn = (NN*)malloc(sizeof(NN));
    nn->inputNeurons = input;
    nn->hiddenNeurons = hidden;
    nn->outputNeurons = output;
    nn->weights1 = (double**)malloc((input + 1) * sizeof(double*));
    nn->weights2 = (double**)malloc((hidden + 1) * sizeof(double*));
    
    for(int i = 0; i <= input; i++) {
        nn->weights1[i] = (double*)malloc(hidden * sizeof(double));
        for(int j = 0; j < hidden; j++) {
            nn->weights1[i][j] = rand() / (RAND_MAX + 1.0);
        }
    }
    
    for(int i = 0; i <= hidden; i++) {
        nn->weights2[i] = (double*)malloc(output * sizeof(double));
        for(int j = 0; j < output; j++) {
            nn->weights2[i][j] = rand() / (RAND_MAX + 1.0);
        }
    }
    
    return nn;
}

// Function to forward pass the input through the neural network
void nn_forward(NN* nn, double* input, double* output) {
    // Calculate hidden layer values
    for(int i = 0; i < nn->hiddenNeurons; i++) {
        double sum = 0.0;
        for(int j = 0; j <= nn->inputNeurons; j++) {
            sum += input[j] * nn->weights1[j][i];
        }
        output[i] = sigmoid(sum);
    }
    
    // Calculate output layer values
    for(int i = 0; i < nn->outputNeurons; i++) {
        double sum = 0.0;
        for(int j = 0; j <= nn->hiddenNeurons; j++) {
            sum += output[j] * nn->weights2[j][i];
        }
        output[i] = sigmoid(sum);
    }
}

// Function to backward pass the error through the neural network
void nn_backward(NN* nn, double* input, double* target, double* delta) {
    // Calculate output layer errors
    for(int i = 0; i < nn->outputNeurons; i++) {
        delta[i] = (target[i] - output[i]) * sigmoid_derivative(output[i]);
    }
    
    // Calculate hidden layer errors
    for(int i = 0; i < nn->hiddenNeurons; i++) {
        double sum = 0.0;
        for(int j = 0; j < nn->outputNeurons; j++) {
            sum += delta[j] * nn->weights2[i][j];
        }
        delta[nn->inputNeurons + i] = sum * sigmoid_derivative(output[i]);
    }
}

// Function to update the neural network weights
void nn_update(NN* nn, double* input, double* target) {
    // Calculate hidden layer values
    double* hidden = (double*)malloc(nn->hiddenNeurons * sizeof(double));
    for(int i = 0; i < nn->hiddenNeurons; i++) {
        double sum = 0.0;
        for(int j = 0; j <= nn->inputNeurons; j++) {
            sum += input[j] * nn->weights1[j][i];
        }
        hidden[i] = sigmoid(sum);
    }
    
    // Calculate output layer values
    double* output = (double*)malloc(nn->outputNeurons * sizeof(double));
    for(int i = 0; i < nn->outputNeurons; i++) {
        double sum = 0.0;
        for(int j = 0; j <= nn->hiddenNeurons; j++) {
            sum += hidden[j] * nn->weights2[j][i];
        }
        output[i] = sigmoid(sum);
    }
    
    // Calculate the error
    double* delta = (double*)malloc(nn->outputNeurons * sizeof(double));
    for(int i = 0; i < nn->outputNeurons; i++) {
        delta[i] = (target[i] - output[i]) * sigmoid_derivative(output[i]);
    }
    
    // Update the weights
    for(int i = 0; i <= nn->inputNeurons; i++) {
        for(int j = 0; j < nn->hiddenNeurons; j++) {
            nn->weights1[i][j] += input[i] * hidden[j] * 0.1;
        }
    }
    
    for(int i = 0; i <= nn->hiddenNeurons; i++) {
        for(int j = 0; j < nn->outputNeurons; j++) {
            nn->weights2[i][j] += hidden[i] * output[j] * 0.1;
        }
    }
    
    free(hidden);
    free(output);
    free(delta);
}

// Main function
int main() {
    // Initialize neural network
    NN* nn = nn_init(784, 256, 10);
    
    // Train the neural network
    for(int i = 0; i < 10000; i++) {
        double* input = (double*)malloc(784 * sizeof(double));
        double* target = (double*)malloc(10 * sizeof(double));
        
        // Generate random input and target values
        for(int j = 0; j < 784; j++) {
            input[j] = rand() / (RAND_MAX + 1.0);
        }
        for(int j = 0; j < 10; j++) {
            if(j == i % 10) {
                target[j] = 1.0;
            } else {
                target[j] = 0.0;
            }
        }
        
        // Forward pass the input through the neural network
        double* output = (double*)malloc(10 * sizeof(double));
        nn_forward(nn, input, output);
        
        // Calculate the error
        double error = 0.0;
        for(int j = 0; j < 10; j++) {
            error += pow(target[j] - output[j], 2.0);
        }
        
        // Backward pass the error through the neural network
        nn_backward(nn, input, target, output);
        
        // Update the neural network weights
        nn_update(nn, input, target);
        
        free(input);
        free(target);
        free(output);
    }
    
    return 0;
}