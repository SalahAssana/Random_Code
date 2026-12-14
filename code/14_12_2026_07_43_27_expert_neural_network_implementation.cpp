#include <iostream>
#include <vector>
#include <cmath>
#include <random>

using namespace std;

class Neuron {
public:
    double weights[784];
    double bias;
    double output;

    Neuron(double bias) : bias(bias) {
        random_device rd;
        mt19937 gen(rd());
        normal_distribution<double> d(0.0, 1.0);
        for (int i = 0; i < 784; i++) {
            weights[i] = d(gen);
        }
    }

    void forwardPropagate(vector<vector<double>>& inputs) {
        output = bias;
        for (int i = 0; i < 784; i++) {
            output += weights[i] * inputs[0][i];
        }
    }

    double getOutput() {
        return sigmoid(output);
    }

private:
    double sigmoid(double x) {
        return 1.0 / (1 + exp(-x));
    }
};

class Layer {
public:
    vector<Neuron*> neurons;

    Layer(int numNeurons, double bias) {
        for (int i = 0; i < numNeurons; i++) {
            neurons.push_back(new Neuron(bias));
        }
    }

    void forwardPropagate(vector<vector<double>>& inputs) {
        for (auto neuron : neurons) {
            neuron->forwardPropagate(inputs);
        }
    }

    vector<double> getOutputs() {
        vector<double> outputs;
        for (auto neuron : neurons) {
            outputs.push_back(neuron->getOutput());
        }
        return outputs;
    }
};

class Network {
public:
    Layer hiddenLayer(256, 0.5);
    Layer outputLayer(10, 1.0);

    void train(vector<vector<double>>& inputs, vector<int>& labels) {
        for (int i = 0; i < 10000; i++) {
            forwardPropagate(inputs[i]);
            backpropagate(hiddenLayer.getOutputs(), labels[i]);
        }
    }

    void forwardPropagate(vector<vector<double>>& inputs) {
        hiddenLayer.forwardPropagate(inputs);
        outputLayer.forwardPropagate(hiddenLayer.getOutputs());
    }

private:
    void backpropagate(vector<double>& outputs, int label) {
        vector<double> errors;
        for (int i = 0; i < 10; i++) {
            double error = outputs[i] - (i == label ? 1.0 : 0.0);
            errors.push_back(error);
        }

        hiddenLayer.forwardPropagate(hiddenLayer.getOutputs());
        outputLayer.forwardPropagate(hiddenLayer.getOutputs());

        for (int i = 0; i < 10; i++) {
            double error = errors[i] * sigmoidDerivative(outputLayer.neurons[i]->output);
            outputLayer.neurons[i]->bias -= 0.1 * error;
            for (int j = 0; j < 784; j++) {
                outputLayer.neurons[i]->weights[j] -= 0.1 * error * hiddenLayer.neurons[j]->getOutput();
            }
        }

        for (auto neuron : hiddenLayer.neurons) {
            double error = 0;
            for (int i = 0; i < 10; i++) {
                error += errors[i] * sigmoidDerivative(neuron->output);
            }
            neuron->bias -= 0.1 * error;
            for (int j = 0; j < 784; j++) {
                neuron->weights[j] -= 0.1 * error * inputs[0][j];
            }
        }
    }

    double sigmoidDerivative(double x) {
        return x * (1 - x);
    }
};

int main() {
    vector<vector<double>> inputs;
    // Add synthetic data if needed
    for (int i = 0; i < 10000; i++) {
        vector<double> input;
        for (int j = 0; j < 784; j++) {
            input.push_back((rand() % 2) * 2 - 1);
        }
        inputs.push_back(input);
    }

    vector<int> labels;
    // Add synthetic data if needed
    for (int i = 0; i < 10000; i++) {
        labels.push_back(i % 10);
    }

    Network network;
    network.train(inputs, labels);

    return 0;
}