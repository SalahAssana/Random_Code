Here is the CUDA code for the Neural Network project:

```cuda
#include <iostream>
#include <cmath>

#define GRID_SIZE 16
#define BLOCK_SIZE 32

__global__ void forwardProp(float *inputData, float *weights, float *biases, float *outputData) {
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    if (idx < inputData.size()) {
        float sum = biases[0];
        for (int i = 0; i < weights.size(); i++) {
            sum += weights[i] * inputData[i];
        }
        outputData[idx] = sigmoid(sum);
    }
}

__global__ void backProp(float *inputData, float *weights, float *biases, float *outputData, float *target) {
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    if (idx < inputData.size()) {
        float error = outputData[idx] - target[0];
        for (int i = 0; i < weights.size(); i++) {
            weights[i] -= 0.1f * error * inputData[i];
        }
        biases[0] -= 0.1f * error;
    }
}

float sigmoid(float x) {
    return 1 / (1 + exp(-x));
}

int main() {
    int numInputs = 784;
    int hiddenUnits = 256;
    int numOutputs = 10;

    float *inputData, *weights, *biases, *outputData, *target;
    cudaMalloc((void **)&inputData, numInputs * sizeof(float));
    cudaMalloc((void **)&weights, (numInputs + hiddenUnits) * sizeof(float));
    cudaMalloc((void **)&biases, hiddenUnits * sizeof(float));
    cudaMalloc((void **)&outputData, hiddenUnits * sizeof(float));
    cudaMalloc((void **)&target, numOutputs * sizeof(float));

    // Initialize data
    float inputDataValues[] = {0.1f};
    cudaMemcpy(inputData, &inputDataValues[0], numInputs * sizeof(float), cudaMemcpyHostToDevice);

    float weightsValues[] = {0.5f};
    cudaMemcpy(weights, &weightsValues[0], (numInputs + hiddenUnits) * sizeof(float), cudaMemcpyHostToDevice);

    float biasesValues[] = {0.1f};
    cudaMemcpy(biases, &biasesValues[0], hiddenUnits * sizeof(float), cudaMemcpyHostToDevice);

    float targetValue = 0.5f;
    cudaMemcpy(target, &targetValue, numOutputs * sizeof(float), cudaMemcpyHostToDevice);

    // Train the network
    int numEpochs = 1000;
    for (int i = 0; i < numEpochs; i++) {
        forwardProp<<<GRID_SIZE, BLOCK_SIZE>>>(inputData, weights, biases, outputData);
        backProp<<<GRID_SIZE, BLOCK_SIZE>>>(inputData, weights, biases, outputData, target);

        // Check for errors
        cudaDeviceSynchronize();
        cudaGetLastError();

        // Print the error after each epoch
        float sum = 0;
        for (int j = 0; j < numOutputs; j++) {
            sum += pow(target[0] - outputData[j], 2);
        }
        std::cout << "Epoch " << i << ": Error = " << sum << std::endl;
    }

    // Clean up
    cudaFree(inputData);
    cudaFree(weights);
    cudaFree(biases);
    cudaFree(outputData);
    cudaFree(target);

    return 0;
}
```