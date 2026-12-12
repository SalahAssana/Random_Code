#include <iostream>
#include <chrono>
#include <vector>
#include <algorithm>

// Structure to represent data points
struct DataPoint {
    int value;
    int key;
};

// Bubble sort algorithm
void bubbleSort(std::vector<DataPoint>& data) {
    bool swapped;
    do {
        swapped = false;
        for (int i = 0; i < data.size() - 1; i++) {
            if (data[i].value > data[i + 1].value) {
                // Swap values
                DataPoint temp = data[i];
                data[i] = data[i + 1];
                data[i + 1] = temp;
                swapped = true;
            }
        }
    } while (swapped);
}

// Selection sort algorithm
void selectionSort(std::vector<DataPoint>& data) {
    int minIndex, maxIndex;

    for (int i = 0; i < data.size() - 1; i++) {
        minIndex = i;
        for (int j = i + 1; j < data.size(); j++) {
            if (data[j].value < data[minIndex].value) {
                minIndex = j;
            }
        }

        maxIndex = i;
        for (int j = i + 1; j < data.size(); j++) {
            if (data[j].value > data[maxIndex].value) {
                maxIndex = j;
            }
        }

        // Swap the minimum and maximum values
        DataPoint temp = data[minIndex];
        data[minIndex] = data[maxIndex];
        data[maxIndex] = temp;
    }
}

// Insertion sort algorithm
void insertionSort(std::vector<DataPoint>& data) {
    for (int i = 1; i < data.size(); i++) {
        DataPoint key = data[i];
        int j = i - 1;

        while (j >= 0 && data[j].value > key.value) {
            // Shift elements to the right
            data[j + 1] = data[j];
            j--;
        }

        // Insert the key at the correct position
        data[j + 1] = key;
    }
}

int main() {
    std::vector<DataPoint> data;

    for (int i = 0; i < 10; i++) {
        DataPoint point;
        point.value = rand() % 100;
        point.key = i;
        data.push_back(point);
    }

    // Bubble sort
    auto startBubble = std::chrono::high_resolution_clock::now();
    bubbleSort(data);
    auto endBubble = std::chrono::high_resolution_clock::now();
    std::cout << "Bubble sort time: "
              << std::chrono::duration_cast<std::chrono::microseconds>(endBubble - startBubble).count()
              << " microseconds" << std::endl;

    // Selection sort
    data.clear();

    for (int i = 0; i < 10; i++) {
        DataPoint point;
        point.value = rand() % 100;
        point.key = i;
        data.push_back(point);
    }

    auto startSelect = std::chrono::high_resolution_clock::now();
    selectionSort(data);
    auto endSelect = std::chrono::high_resolution_clock::now();
    std::cout << "Selection sort time: "
              << std::chrono::duration_cast<std::chrono::microseconds>(endSelect - startSelect).count()
              << " microseconds" << std::endl;

    // Insertion sort
    data.clear();

    for (int i = 0; i < 10; i++) {
        DataPoint point;
        point.value = rand() % 100;
        point.key = i;
        data.push_back(point);
    }

    auto startInsert = std::chrono::high_resolution_clock::now();
    insertionSort(data);
    auto endInsert = std::chrono::high_resolution_clock::now();
    std::cout << "Insertion sort time: "
              << std::chrono::duration_cast<std::chrono::microseconds>(endInsert - startInsert).count()
              << " microseconds" << std::endl;

    return 0;
}