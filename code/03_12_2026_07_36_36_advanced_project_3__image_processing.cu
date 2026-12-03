Here is the CUDA code for the project:

```cuda
#include <iostream>
#include <cstdlib>
#include <cmath>
#include "cuda_runtime.h"

// Define constants
#define WIDTH 512
#define HEIGHT 512
#define FILTER_SIZE 3
#define THREADS_PER_BLOCK 16

// Host function to read image from file and perform processing
__global__ void filterKernel(float *image, float *filteredImage, int width, int height) {
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;

    if (x < width && y < height) {
        float sum = 0.0f;
        for (int i = -FILTER_SIZE; i <= FILTER_SIZE; i++) {
            for (int j = -FILTER_SIZE; j <= FILTER_SIZE; j++) {
                int neighborX = x + i;
                int neighborY = y + j;

                if (neighborX >= 0 && neighborX < width && neighborY >= 0 && neighborY < height) {
                    sum += image[neighborX * height + neighborY];
                }
            }
        }

        filteredImage[x * height + y] = sum / (FILTER_SIZE * FILTER_SIZE);
    }
}

int main() {
    // Allocate memory on host
    float *imageHost, *filteredImageHost;
    imageHost = (float *)malloc(WIDTH * HEIGHT * sizeof(float));
    filteredImageHost = (float *)malloc(WIDTH * HEIGHT * sizeof(float));

    // Initialize image data
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            imageHost[i * HEIGHT + j] = sin(i * 0.1f) * cos(j * 0.2f);
        }
    }

    // Copy memory to device
    float *imageDevice, *filteredImageDevice;
    cudaMalloc((void **)&imageDevice, WIDTH * HEIGHT * sizeof(float));
    cudaMalloc((void **)&filteredImageDevice, WIDTH * HEIGHT * sizeof(float));

    cudaMemcpy(imageDevice, imageHost, WIDTH * HEIGHT * sizeof(float), cudaMemcpyHostToDevice);

    // Launch kernel
    dim3 block(THREADS_PER_BLOCK, THREADS_PER_BLOCK);
    dim3 grid((WIDTH + block.x - 1) / block.x, (HEIGHT + block.y - 1) / block.y);

    filterKernel<<<grid, block>>>(imageDevice, filteredImageDevice, WIDTH, HEIGHT);

    // Copy result from device
    cudaMemcpy(filteredImageHost, filteredImageDevice, WIDTH * HEIGHT * sizeof(float), cudaMemcpyDeviceToHost);

    // Print results
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            std::cout << " " << filteredImageHost[i * HEIGHT + j];
        }
        std::cout << "\n";
    }

    // Free memory
    free(imageHost);
    free(filteredImageHost);

    cudaFree(imageDevice);
    cudaFree(filteredImageDevice);

    return 0;
}
```