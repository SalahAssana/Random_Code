#include <iostream>
#include <vector>

using namespace std;

// Sudoku board representation as a 2D vector
class SudokuBoard {
public:
    int size;
    vector<vector<int>> grid;

    SudokuBoard(int n) : size(n), grid(n, vector<int>(n)) {}
};

// Function to check if a number can be placed in the given row and column
bool isValidPlacement(SudokuBoard& board, int row, int col, int num) {
    // Check the row
    for (int i = 0; i < board.size; i++) {
        if (board.grid[row][i] == num) {
            return false;
        }
    }

    // Check the column
    for (int i = 0; i < board.size; i++) {
        if (board.grid[i][col] == num) {
            return false;
        }
    }

    // Check the box
    int boxRow = row - row % 3;
    int boxCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board.grid[boxRow + i][boxCol + j] == num) {
                return false;
            }
        }
    }

    return true;
}

// Function to solve the Sudoku puzzle using backtracking
bool solveSudoku(SudokuBoard& board, int row = 0, int col = 0) {
    if (row == board.size - 1 && col == 0) {
        return true; // Puzzle solved
    }

    while (col < board.size) {
        if (board.grid[row][col] > 0) {
            col++; // Move to the next column
            continue;
        }

        for (int num = 1; num <= board.size; num++) {
            if (isValidPlacement(board, row, col, num)) {
                board.grid[row][col] = num;
                if (solveSudoku(board, row, col + 1)) {
                    return true;
                }
                board.grid[row][col] = 0; // Backtrack
            }
        }

        return false;
    }

    return false;
}

int main() {
    SudokuBoard board(9);

    // Initialize the Sudoku puzzle (you can modify this to test different puzzles)
    board.grid[0][0] = 5;
    board.grid[1][1] = 3;
    board.grid[4][7] = 8;

    if (!solveSudoku(board)) {
        cout << "No solution found." << endl;
    } else {
        // Print the solved Sudoku puzzle
        for (int i = 0; i < board.size; i++) {
            for (int j = 0; j < board.size; j++) {
                cout << board.grid[i][j] << " ";
            }
            cout << endl;
        }
    }

    return 0;
}