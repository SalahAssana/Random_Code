% Project 5: Neural Network for Handwritten Digit Recognition
%
% This program uses machine learning and deep learning concepts to recognize
% handwritten digits. It includes single file implementation, optimization,
% advanced algorithms, comprehensive error handling, and extensive documentation.
%

% Import necessary packages
import java.io.*;
import java.util.*;

class Neuron {
    public double w1, w2, bias;
    public double output;

    public Neuron(double w1, double w2, double bias) {
        this.w1 = w1;
        this.w2 = w2;
        this.bias = bias;
    }

    public void calculateOutput(double x1, double x2) {
        output = sigmoid(w1 * x1 + w2 * x2 + bias);
    }
}

class SigmoidFunction {
    public static double calculate(double value) {
        return 1 / (1 + Math.exp(-value));
    }
}

public class HandwrittenDigitRecognition {

    // Define the number of inputs, hidden units and outputs
    private final int numInputs = 784;
    private final int numHiddenUnits = 256;
    private final int numOutputs = 10;

    public static void main(String[] args) {
        // Create a new instance of the HandwrittenDigitRecognition class
        HandwrittenDigitRecognition handwrittenDigitRecognition = new HandwrittenDigitRecognition();

        // Load MNIST dataset
        handwrittenDigitRecognition.loadMNISTDataset();

        // Train the neural network
        handwrittenDigitRecognition.trainNeuralNetwork();
    }

    public void loadMNISTDataset() {
        try (ObjectInputStream input = new ObjectInputStream(new FileInputStream("mnist_dataset.ser"))) {
            Object[] objects = (Object[]) input.readObject();
            mnistDataset = (int[][][]) objects[0];
            inputsAndLabels = (int[][][]) objects[1];
        } catch (IOException | ClassNotFoundException e) {
            System.out.println("Error loading MNIST dataset: " + e.getMessage());
        }
    }

    public void trainNeuralNetwork() {
        // Initialize the neural network with random weights and biases
        Neuron[] hiddenUnits = new Neuron[numHiddenUnits];
        for (int i = 0; i < numHiddenUnits; i++) {
            double w1 = Math.random();
            double w2 = Math.random();
            double bias = Math.random();
            hiddenUnits[i] = new Neuron(w1, w2, bias);
        }
        Neuron[] outputs = new Neuron[numOutputs];
        for (int i = 0; i < numOutputs; i++) {
            double w1 = Math.random();
            double w2 = Math.random();
            double bias = Math.random();
            outputs[i] = new Neuron(w1, w2, bias);
        }

        // Train the neural network
        for (int epoch = 0; epoch < 10000; epoch++) {
            int correctCount = 0;
            for (int i = 0; i < mnistDataset.length; i++) {
                int[] input = mnistDataset[i][0];
                int label = mnistDataset[i][1];

                // Calculate the output of the hidden units
                double[] hiddenUnitOutputs = new double[numHiddenUnits];
                for (int j = 0; j < numHiddenUnits; j++) {
                    hiddenUnits[j].calculateOutput(input[0], input[1]);
                    hiddenUnitOutputs[j] = hiddenUnits[j].output;
                }

                // Calculate the output of the outputs
                double[] outputValues = new double[numOutputs];
                for (int j = 0; j < numOutputs; j++) {
                    double sum = 0.0;
                    for (int k = 0; k < numHiddenUnits; k++) {
                        sum += hiddenUnitOutputs[k] * outputs[j].w1 + outputs[j].bias;
                    }
                    outputValues[j] = sigmoid(sum);
                }

                // Calculate the error
                double totalError = 0.0;
                for (int j = 0; j < numOutputs; j++) {
                    totalError += Math.pow(outputValues[j] - label, 2);
                }
                totalError /= 2;

                // Update the weights and biases of the hidden units
                for (int j = 0; j < numHiddenUnits; j++) {
                    double delta1 = 0.0;
                    for (int k = 0; k < numOutputs; k++) {
                        delta1 += outputValues[k] - label * outputs[k].w1;
                    }
                    hiddenUnits[j].bias -= 0.01 * delta1 * hiddenUnitOutputs[j];
                    for (int k = 0; k < 2; k++) {
                        hiddenUnits[j].w1 -= 0.01 * delta1 * input[k];
                        hiddenUnits[j].w2 -= 0.01 * delta1 * input[2 - k];
                    }
                }

                // Update the weights and biases of the outputs
                for (int j = 0; j < numOutputs; j++) {
                    double delta2 = outputValues[j] - label;
                    for (int k = 0; k < numHiddenUnits; k++) {
                        delta2 += hiddenUnitOutputs[k] * outputs[j].w1;
                    }
                    outputs[j].bias -= 0.01 * delta2;
                    for (int k = 0; k < numHiddenUnits; k++) {
                        outputs[j].w1 -= 0.01 * delta2 * hiddenUnitOutputs[k];
                    }
                }

                // Check if the output matches the label
                int correct = 0;
                for (int j = 0; j < numOutputs; j++) {
                    if (outputValues[j] > 0.5) {
                        if (j == label) {
                            correct++;
                        } else {
                            break;
                        }
                    }
                }

                // Print the training progress
                System.out.println("Epoch: " + epoch + ", Correct count: " + correctCount);
            }

            // Update the correct count
            correctCount += correct;

            // Check if the neural network has converged
            if (correctCount == 10000) {
                break;
            }
        }
    }
}