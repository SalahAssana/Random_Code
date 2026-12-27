#include <iostream>
#include <chrono>
#include <random>
#include <algorithm>

const int ARRAY_SIZE = 10000;

void insertionSort(int arr[], int n) {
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

void mergeSort(int arr[], int n) {
    if (n > 1) {
        int mid = n / 2;
        int left[ARRAY_SIZE], right[ARRAY_SIZE];

        for (int i = 0; i < mid; i++) {
            left[i] = arr[i];
        }
        for (int i = mid; i < n; i++) {
            right[i - mid] = arr[i];
        }

        mergeSort(left, mid);
        mergeSort(right, n - mid);

        int i = 0, j = 0, k = 0;
        while (i < mid && j < n - mid) {
            if (left[i] <= right[j]) {
                arr[k++] = left[i++];
            } else {
                arr[k++] = right[j++];
            }
        }

        while (i < mid) {
            arr[k++] = left[i++];
        }

        while (j < n - mid) {
            arr[k++] = right[j++];
        }
    }
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pivotIndex = partition(arr, low, high);

        quickSort(arr, low, pivotIndex);
        quickSort(arr, pivotIndex + 1, high);
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            std::swap(arr[i], arr[j]);
        }
    }

    std::swap(arr[i + 1], arr[high]);
    return (i + 1);
}

int main() {
    // Generate random integers
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 100);

    int* array = new int[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = dis(gen);
    }

    // Measure time complexity
    auto startInsertionSort = std::chrono::high_resolution_clock::now();
    insertionSort(array, ARRAY_SIZE);
    auto endInsertionSort = std::chrono::high_resolution_clock::now();

    auto startMergeSort = std::chrono::high_resolution_clock::now();
    mergeSort(array, ARRAY_SIZE);
    auto endMergeSort = std::chrono::high_resolution_clock::now();

    auto startQuickSort = std::chrono::high_resolution_clock::now();
    quickSort(array, 0, ARRAY_SIZE - 1);
    auto endQuickSort = std::chrono::high_resolution_clock::now();

    // Print results
    std::cout << "Insertion Sort: "
              << std::chrono::duration_cast<std::chrono::microseconds>(endInsertionSort - startInsertionSort).count()
              << " microseconds" << std::endl;

    std::cout << "Merge Sort: "
              << std::chrono::duration_cast<std::chrono::microseconds>(endMergeSort - startMergeSort).count()
              << " microseconds" << std::endl;

    std::cout << "Quick Sort: "
              << std::chrono::duration_cast<std::chrono::microseconds>(endQuickSort - startQuickSort).count()
              << " microseconds" << std::endl;

    delete[] array;
    return 0;
}