#include <iostream>
#include <vector>
#include <stack>
#include <queue>
#include <random>

using namespace std;

// Define a struct to represent a cell in the maze
struct Cell {
    bool wall;
    bool visited;
};

// Function to generate a random integer between 0 and max (inclusive)
int randInt(int max) {
    return rand() % (max + 1);
}

// Class to represent a maze
class Maze {
public:
    Maze(int width, int height) : width(width), height(height), cells(width * height) {
        for (int i = 0; i < cells.size(); ++i) {
            cells[i].wall = true;
            cells[i].visited = false;
        }
    }

    // Function to generate the maze
    void generateMaze() {
        stack<Cell*> currentPath;
        Cell* currentCell = &cells[0];
        while (!currentPath.empty()) {
            currentCell->visited = true;
            if (randInt(1) % 2 == 0) {
                // Choose a random unvisited neighbor
                int dir = randInt(4);
                switch (dir) {
                    case 0: // Left
                        if (currentCell - width >= &cells[0]) {
                            currentPath.push(currentCell - width);
                            currentCell = currentCell - width;
                        } else {
                            break;
                        }
                    case 1: // Right
                        if (currentCell + width < &cells.back()) {
                            currentPath.push(currentCell + width);
                            currentCell = currentCell + width;
                        } else {
                            break;
                        }
                    case 2: // Up
                        if (currentCell - 1 >= &cells[0]) {
                            currentPath.push(&cells[currentCell - cells.size() / width]);
                            currentCell = &cells[currentCell - cells.size() / width];
                        } else {
                            break;
                        }
                    case 3: // Down
                        if (currentCell + 1 < cells.size()) {
                            currentPath.push(&cells[currentCell + 1]);
                            currentCell = &cells[currentCell + 1];
                        } else {
                            break;
                        }
                }
            } else {
                if (!currentPath.empty()) {
                    currentCell = currentPath.top();
                    currentPath.pop();
                }
            }
        }

        // Remove walls to create the maze
        int i = 0;
        while (i < cells.size()) {
            if (cells[i].visited) {
                cells[i].wall = false;
            } else {
                break;
            }
            ++i;
        }
    }

    // Function to print the maze
    void printMaze() {
        for (int i = 0; i < height; ++i) {
            for (int j = 0; j < width; ++j) {
                if (!cells[i * width + j].wall) {
                    cout << " ";
                } else {
                    cout << "#";
                }
            }
            cout << endl;
        }
    }

private:
    int width;
    int height;
    vector<Cell> cells;
};

int main() {
    srand(time(0));
    Maze maze(21, 11);
    maze.generateMaze();
    maze.printMaze();
    return 0;
}