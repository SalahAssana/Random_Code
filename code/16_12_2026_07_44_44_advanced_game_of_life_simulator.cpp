#include <iostream>
#include <vector>
#include <random>

using namespace std;

const int WIDTH = 50;
const int HEIGHT = 20;
const int GENERATIONS = 1000;

class Cell {
public:
    bool alive;
};

class GameOfLife {
private:
    vector<vector<Cell>> grid;
    random_device rd;
    mt19937 gen(rd());

public:
    GameOfLife() : grid(WIDTH, vector<Cell>(HEIGHT)) {
        for (int i = 0; i < WIDTH; ++i) {
            for (int j = 0; j < HEIGHT; ++j) {
                if (gen() % 2 == 1) {
                    grid[i][j].alive = true;
                } else {
                    grid[i][j].alive = false;
                }
            }
        }
    }

    void nextGeneration() {
        vector<vector<Cell>> newGrid(WIDTH, vector<Cell>(HEIGHT));
        for (int i = 0; i < WIDTH; ++i) {
            for (int j = 0; j < HEIGHT; ++j) {
                int livingNeighbors = countLivingNeighbors(i, j);
                if (grid[i][j].alive && (livingNeighbors == 2 || livingNeighbors == 3)) {
                    newGrid[i][j].alive = true;
                } else if (!grid[i][j].alive && livingNeighbors == 3) {
                    newGrid[i][j].alive = true;
                } else {
                    newGrid[i][j].alive = false;
                }
            }
        }
        grid = move(newGrid);
    }

    int countLivingNeighbors(int i, int j) {
        int livingNeighbors = 0;
        for (int x = -1; x <= 1; ++x) {
            for (int y = -1; y <= 1; ++y) {
                if (i + x >= 0 && i + x < WIDTH && j + y >= 0 && j + y < HEIGHT) {
                    livingNeighbors += grid[i + x][j + y].alive;
                }
            }
        }
        return livingNeighbors - (grid[i][j].alive ? 1 : 0);
    }

    void printGrid() {
        for (int i = 0; i < WIDTH; ++i) {
            for (int j = 0; j < HEIGHT; ++j) {
                if (grid[i][j].alive) {
                    cout << "* ";
                } else {
                    cout << ". ";
                }
            }
            cout << endl;
        }
    }

};

int main() {
    GameOfLife game;
    for (int i = 0; i < GENERATIONS; ++i) {
        game.printGrid();
        cout << endl;
        game.nextGeneration();
    }
    return 0;
}