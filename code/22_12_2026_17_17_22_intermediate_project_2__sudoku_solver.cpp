#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Sudoku puzzle structure
struct Sudoku {
    vector<vector<int>> grid;
};

// Function to check if a number can be placed in the given position
bool isValid(Sudoku& sudoku, int row, int col, int num) {
    // Check the row
    for (int i = 0; i < sudoku.grid.size(); i++) {
        if (sudoku.grid[row][i] == num) {
            return false;
        }
    }

    // Check the column
    for (int i = 0; i < sudoku.grid[0].size(); i++) {
        if (sudoku.grid[i][col] == num) {
            return false;
        }
    }

    // Check the box
    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (sudoku.grid[startRow + i][startCol + j] == num) {
                return false;
            }
        }
    }

    return true;
}

// Function to solve the Sudoku puzzle
bool solveSudoku(Sudoku& sudoku, int row = 0, int col = 0) {
    if (row == sudoku.grid.size()) {
        return true;
    }

    if (col >= sudoku.grid[0].size()) {
        return solveSudoku(sudoku, row + 1, 0);
    }

    if (sudoku.grid[row][col] != 0) {
        return solveSudoku(sudoku, row, col + 1);
    }

    for (int num = 1; num <= sudoku.grid[0].size(); num++) {
        if (isValid(sudoku, row, col, num)) {
            sudoku.grid[row][col] = num;
            if (solveSudoku(sudoku, row, col + 1)) {
                return true;
            }
            sudoku.grid[row][col] = 0;
        }
    }

    return false;
}

// Function to print the Sudoku puzzle
void printSudoku(Sudoku& sudoku) {
    for (int i = 0; i < sudoku.grid.size(); i++) {
        for (int j = 0; j < sudoku.grid[0].size(); j++) {
            cout << sudoku.grid[i][j] << " ";
        }
        cout << endl;
    }
}

int main() {
    Sudoku sudoku;
    sudoku.grid.resize(9);
    for (int i = 0; i < sudoku.grid.size(); i++) {
        sudoku.grid[i].resize(9);
    }

    // Fill the grid with some numbers
    sudoku.grid[0][0] = 5;
    sudoku.grid[1][1] = 3;
    sudoku.grid[2][2] = 8;
    sudoku.grid[3][4] = 6;
    sudoku.grid[4][7] = 9;
    sudoku.grid[6][5] = 7;
    sudoku.grid[8][0] = 2;

    // Solve the Sudoku puzzle
    if (solveSudoku(sudoku)) {
        printSudoku(sudoku);
    } else {
        cout << "No solution exists." << endl;
    }

    return 0;
}
