#include <iostream>
#include <vector>
#include <algorithm>

// Structure to represent an array of integers
struct Array {
    int* data;
    int size;
};

// Function to generate a random array of integers
Array generateRandomArray(int size) {
    Array arr;
    arr.data = new int[size];
    for (int i = 0; i < size; ++i) {
        arr.data[i] = rand() % 100;
    }
    arr.size = size;
    return arr;
}

// Function to visualize an array of integers
void visualizeArray(const Array& arr) {
    for (int i = 0; i < arr.size; ++i) {
        std::cout << arr.data[i] << " ";
    }
    std::cout << std::endl;
}

// Bubble sort algorithm implementation
void bubbleSort(Array& arr) {
    bool swapped;
    do {
        swapped = false;
        for (int i = 0; i < arr.size - 1; ++i) {
            if (arr.data[i] > arr.data[i + 1]) {
                int temp = arr.data[i];
                arr.data[i] = arr.data[i + 1];
                arr.data[i + 1] = temp;
                swapped = true;
            }
        }
    } while (swapped);
}

// Selection sort algorithm implementation
void selectionSort(Array& arr) {
    for (int i = 0; i < arr.size - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < arr.size; ++j) {
            if (arr.data[j] < arr.data[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            int temp = arr.data[i];
            arr.data[i] = arr.data[minIndex];
            arr.data[minIndex] = temp;
        }
    }
}

int main() {
    srand(time(0)); // Seed random number generator

    Array arr = generateRandomArray(10);

    std::cout << "Original array: ";
    visualizeArray(arr);

    bubbleSort(arr);
    std::cout << "Bubble sort: ";
    visualizeArray(arr);

    selectionSort(arr);
    std::cout << "Selection sort: ";
    visualizeArray(arr);

    return 0;
}