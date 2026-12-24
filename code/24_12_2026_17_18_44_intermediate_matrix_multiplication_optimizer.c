#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure to represent a matrix
typedef struct {
    int** data;
    int rows;
    int cols;
} Matrix;

// Function to create a new matrix with the given dimensions and random values
Matrix* create_matrix(int rows, int cols) {
    Matrix* mat = (Matrix*)malloc(sizeof(Matrix));
    mat->rows = rows;
    mat->cols = cols;

    // Initialize data as a 2D array of pointers
    mat->data = (int**)malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++) {
        mat->data[i] = (int*)malloc(cols * sizeof(int));
    }

    // Fill the matrix with random values
    srand(time(NULL));
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            mat->data[i][j] = rand() % 10;
        }
    }

    return mat;
}

// Function to print a matrix
void print_matrix(Matrix* mat) {
    for (int i = 0; i < mat->rows; i++) {
        for (int j = 0; j < mat->cols; j++) {
            printf("%d ", mat->data[i][j]);
        }
        printf("\n");
    }
}

// Function to multiply two matrices
Matrix* matrix_multiply(Matrix* a, Matrix* b) {
    if (a->cols != b->rows) {
        // Check if the matrices can be multiplied
        printf("Error: Matrices cannot be multiplied\n");
        return NULL;
    }

    Matrix* result = create_matrix(a->rows, b->cols);

    for (int i = 0; i < a->rows; i++) {
        for (int j = 0; j < b->cols; j++) {
            int sum = 0;
            for (int k = 0; k < a->cols; k++) {
                sum += a->data[i][k] * b->data[k][j];
            }
            result->data[i][j] = sum;
        }
    }

    return result;
}

// Main function
int main() {
    // Create two matrices with random values
    Matrix* A = create_matrix(3, 4);
    Matrix* B = create_matrix(4, 2);

    // Print the matrices
    printf("Matrix A:\n");
    print_matrix(A);
    printf("Matrix B:\n");
    print_matrix(B);

    // Multiply the matrices
    Matrix* C = matrix_multiply(A, B);

    if (C != NULL) {
        // Print the result
        printf("Result of matrix multiplication:\n");
        print_matrix(C);

        // Free memory
        free(A->data);
        free(B->data);
        free(C->data);
        free(A);
        free(B);
        free(C);
    }

    return 0;
}