#include <iostream>
#include <chrono>
#include <vector>
#include <algorithm>

// Define a struct to hold sorting algorithm information
struct SortingAlgorithm {
    std::string name;
    void (*sortFunction)(int*, int);
};

void bubbleSort(int* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void selectionSort(int* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        std::swap(arr[i], arr[minIndex]);
    }
}

void insertionSort(int* arr, int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int main() {
    // Define the sorting algorithms and their corresponding functions
    SortingAlgorithm algorithms[] = {
        {"Bubble Sort", bubbleSort},
        {"Selection Sort", selectionSort},
        {"Insertion Sort", insertionSort}
    };

    int n = 10000; // Size of the array to be sorted
    std::vector<int> data(n);

    // Generate random data
    for (int i = 0; i < n; i++) {
        data[i] = rand() % 100;
    }

    // Measure and compare the sorting times
    for (const auto& algorithm : algorithms) {
        int* arr = &data[0];
        auto start = std::chrono::high_resolution_clock::now();
        algorithm.sortFunction(arr, n);
        auto end = std::chrono::high_resolution_clock::now();

        // Calculate and display the sorting time
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        std::cout << "Sorting " << algorithm.name << ": " << duration.count() << " microseconds" << std::endl;
    }

    return 0;
}