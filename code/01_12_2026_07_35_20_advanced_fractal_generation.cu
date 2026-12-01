Here is the CUDA code for fractal generation:

```cuda
#include <iostream>
#include <cuda_runtime.h>

// Structure to hold complex number data
struct Complex {
    float re;
    float im;
};

// Kernel function to generate Mandelbrot set
__global__ void mandelbrotKernel(float* output, int width, int height, float xmin, float xmax, float ymin, float ymax) {
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    if (idx >= width * height) return;

    int x = idx % width;
    int y = idx / width;

    float cx = xmin + (xmax - xmin) * (x / static_cast<float>(width));
    float cy = ymin + (ymax - ymin) * (y / static_cast<float>(height));

    Complex z = {0.0f, 0.0f};
    int maxIter = 256;
    for (int i = 0; i < maxIter && z.re * z.re + z.im * z.im <= 4.0f; ++i) {
        float newRe = z.re * z.re - z.im * z.im + cx;
        float newIm = 2.0f * z.re * z.im + cy;
        z = {newRe, newIm};
    }

    output[idx] = (z.re * z.re + z.im * z.im <= 4.0f) ? (1.0f - static_cast<float>(i) / maxIter) : 0.0f;
}

int main() {
    int width = 1024, height = 1024;
    float xmin = -2.5f, xmax = 1.0f, ymin = -1.5f, ymax = 1.5f;

    // Allocate memory on host
    float* hostOutput = new float[width * height];

    // Allocate memory on device
    float* deviceOutput;
    cudaMalloc((void**)&deviceOutput, width * height * sizeof(float));

    // Launch kernel
    int blockSize = 32;
    int gridSize = (width + blockSize - 1) / blockSize;
    mandelbrotKernel<<<gridSize, blockSize>>>(deviceOutput, width, height, xmin, xmax, ymin, ymax);

    // Copy results from device to host
    cudaDeviceSynchronize();
    cudaMemcpy(hostOutput, deviceOutput, width * height * sizeof(float), cudaMemcpyDeviceToHost);

    // Display the fractal
    for (int i = 0; i < width; ++i) {
        for (int j = 0; j < height; ++j) {
            float value = hostOutput[i * height + j];
            if (value > 0.5f) {
                std::cout << "* ";
            } else {
                std::cout << "  ";
            }
        }
        std::cout << "\n";
    }

    // Free memory
    delete[] hostOutput;
    cudaFree(deviceOutput);

    return 0;
}
```