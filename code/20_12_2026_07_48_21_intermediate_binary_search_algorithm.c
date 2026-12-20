#include <stdio.h>
#include <stdlib.h>

// Function to perform binary search
int binarySearch(int arr[], int target, int low, int high) {
    if (high >= low) {
        int mid = (low + high) / 2;

        // If element found at mid
        if (arr[mid] == target)
            return mid;

        // If element greater than mid, then it can only be present in right subarray
        else if (arr[mid] > target)
            return binarySearch(arr, target, low, mid - 1);

        // Else the element can only be present in left subarray
        else
            return binarySearch(arr, target, mid + 1, high);
    }

    // We reached here when element was not present in array
    return -1;
}

// Function to visualize the process using ASCII art
void visualizeProcess(int arr[], int target, int result) {
    int low = 0, high = sizeof(arr) / sizeof(arr[0]) - 1;

    printf("Searching for %d in sorted array: ", target);

    while (low <= high) {
        int mid = (low + high) / 2;

        if (result == mid)
            printf("\nFound at index %d\n", mid);
        else if (arr[mid] > target)
            printf(">%d|", arr[mid]);
        else
            printf("<%d|", arr[mid]);

        low = mid + 1;
    }

    printf("\n");
}

int main() {
    int n, target;

    printf("Enter the number of elements in the array: ");
    scanf("%d", &n);

    int arr[n];

    for (int i = 0; i < n; i++) {
        printf("Enter element %d: ", i + 1);
        scanf("%d", &arr[i]);
    }

    printf("Enter the target element to search: ");
    scanf("%d", &target);

    int result = binarySearch(arr, target, 0, n - 1);

    if (result != -1)
        visualizeProcess(arr, target, result);
    else
        printf("Element not found in array.\n");

    return 0;
}