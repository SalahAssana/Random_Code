#include <iostream>
#include <vector>
#include <algorithm>

// Define the Game of Life class
class GameOfLife {
public:
    // Constructor to initialize the game grid
    GameOfLife(int gridSize) : gridSize_(gridSize), grid_(new std::vector<std::vector<bool>>(gridSize, std::vector<bool>(gridSize, false))) {}

    // Destructor to clean up memory
    ~GameOfLife() { delete[] grid_; }

    // Function to set a cell in the game grid
    void setCell(int x, int y) {
        if (x >= 0 && x < gridSize_ && y >= 0 && y < gridSize_) {
            grid_[x][y] = true;
        }
    }

    // Function to get the state of a cell in the game grid
    boolgetCell(int x, int y) {
        if (x >= 0 && x < gridSize_ && y >= 0 && y < gridSize_) {
            return grid_[x][y];
        } else {
            return false;
        }
    }

    // Function to update the game grid according to Conway's rules
    void update() {
        std::vector<std::vector<bool>> newGrid(gridSize_, std::vector<bool>(gridSize_, false));

        for (int x = 0; x < gridSize_; x++) {
            for (int y = 0; y < gridSize_; y++) {
                int liveNeighbors = countLiveNeighbors(x, y);

                if (getCell(x, y)) {
                    // Cell is alive
                    newGrid[x][y] = (liveNeighbors == 2 || liveNeighbors == 3);
                } else {
                    // Cell is dead
                    newGrid[x][y] = (liveNeighbors == 3);
                }
            }
        }

        grid_ = new std::vector<std::vector<bool>>(gridSize_, std::vector<bool>(gridSize_, false));
        for (int x = 0; x < gridSize_; x++) {
            for (int y = 0; y < gridSize_; y++) {
                grid_[x][y] = newGrid[x][y];
            }
        }
    }

    // Function to count the number of live neighbors for a cell
    int countLiveNeighbors(int x, int y) {
        int count = 0;

        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (dx == 0 && dy == 0) continue;
                int newX = x + dx;
                int newY = y + dy;

                if (newX >= 0 && newX < gridSize_ && newY >= 0 && newY < gridSize_) {
                    count += getCell(newX, newY) ? 1 : 0;
                }
            }
        }

        return count;
    }

private:
    int gridSize_;
    std::vector<std::vector<bool>>* grid_;
};

int main() {
    // Create a Game of Life instance with a 10x10 grid
    GameOfLife game(10);

    // Initialize the game grid
    for (int x = 0; x < 5; x++) {
        for (int y = 0; y < 10; y++) {
            game.setCell(x, y);
        }
    }

    // Run the game simulation for 100 generations
    for (int i = 0; i < 100; i++) {
        game.update();
        std::cout << "Generation " << i + 1 << ":";
        for (int x = 0; x < 10; x++) {
            for (int y = 0; y < 10; y++) {
                if (game.getCell(x, y)) {
                    std::cout << "* ";
                } else {
                    std::cout << ". ";
                }
            }
            std::cout << "\n";
        }
    }

    return 0;
}