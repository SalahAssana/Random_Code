import numpy as np

def matrix_multiply(A, B):
    """
    Multiplies two matrices A and B.

    Args:
        A (numpy array): The first matrix
        B (numpy array): The second matrix

    Returns:
        C (numpy array): The product of the two matrices
    """
    if len(A[0]) != len(B):
        raise ValueError("Matrices cannot be multiplied")

    C = np.zeros((len(A), len(B[0])))

    for i in range(len(A)):
        for j in range(len(B[0])):
            for k in range(len(B)):
                C[i][j] += A[i][k] * B[k][j]

    return C

def main():
    # Define two matrices
    A = np.array([[1, 2], [3, 4]])
    B = np.array([[5, 6], [7, 8]])

    # Multiply the matrices
    C = matrix_multiply(A, B)

    print("Matrix A:")
    print(A)
    print("\nMatrix B:")
    print(B)
    print("\nProduct Matrix C:")
    print(C)

if __name__ == '__main__':
    main()