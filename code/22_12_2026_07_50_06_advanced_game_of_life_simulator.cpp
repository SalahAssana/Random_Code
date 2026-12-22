#include <iostream>
#include <vector>
#include <queue>
#include <stack>

using namespace std;

const int MAX_SIZE = 50; // Maximum size of the grid
const int DEAD = 0;
const int ALIVE = 1;

class GameOfLife {
public:
    vector<vector<int>> grid; // The game grid
    int rows, cols; // Number of rows and columns in the grid

    GameOfLife(int rowSize, int colSize) : rows(rowSize), cols(colSize) {
        for (int i = 0; i < rowSize; i++) {
            vector<int> row;
            for (int j = 0; j < colSize; j++) {
                row.push_back(DEAD); // Initialize all cells as dead
            }
            grid.push_back(row);
        }
    }

    void setCell(int row, int col, int state) {
        if (row >= 0 && row < rows && col >= 0 && col < cols) {
            grid[row][col] = state;
        }
    }

    void printGrid() {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] == ALIVE) {
                    cout << "* ";
                } else {
                    cout << ". ";
                }
            }
            cout << endl;
        }
    }

    void nextGeneration() {
        vector<vector<int>> newGrid(rows, vector<int>(cols)); // Create a new grid for the next generation

        // Apply the rules of Conway's Game of Life
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                int liveNeighbors = countLiveNeighbors(i, j);
                if (grid[i][j] == ALIVE) { // Cell is alive
                    if (liveNeighbors < 2 || liveNeighbors > 3) {
                        newGrid[i][j] = DEAD;
                    } else {
                        newGrid[i][j] = ALIVE;
                    }
                } else { // Cell is dead
                    if (liveNeighbors == 3) {
                        newGrid[i][j] = ALIVE;
                    } else {
                        newGrid[i][j] = DEAD;
                    }
                }
            }
        }

        grid = newGrid; // Update the current grid with the new generation
    }

    int countLiveNeighbors(int row, int col) {
        int liveNeighbors = 0;

        for (int i = -1; i <= 1; i++) { // Check rows
            for (int j = -1; j <= 1; j++) { // Check columns
                if ((i == 0 && j == 0) || row + i < 0 || row + i >= rows || col + j < 0 || col + j >= cols) {
                    continue;
                }

                if (grid[row + i][col + j] == ALIVE) {
                    liveNeighbors++;
                }
            }
        }

        return liveNeighbors;
    }

};

int main() {
    GameOfLife game(20, 30); // Create a new game with a 20x30 grid

    // Set some initial cells to be alive
    game.setCell(5, 5, ALIVE);
    game.setCell(5, 6, ALIVE);
    game.setCell(5, 7, ALIVE);

    game.printGrid(); // Print the initial grid

    for (int i = 0; i < 10; i++) {
        game.nextGeneration();
        cout << "Next Generation:" << endl;
        game.printGrid();
        cout << endl;
    }

    return 0;
}