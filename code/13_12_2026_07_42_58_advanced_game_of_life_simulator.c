#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define constants for Game of Life
#define WIDTH 80
#define HEIGHT 25
#define ALIVE 1
#define DEAD 0
#define GENERATIONS 100

// Structure to represent a cell in the grid
typedef struct {
    int state; // 0: dead, 1: alive
} Cell;

// Function to initialize the grid with random states
void initGrid(Cell *grid) {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 2) {
                grid[i*WIDTH + j].state = ALIVE;
            } else {
                grid[i*WIDTH + j].state = DEAD;
            }
        }
    }
}

// Function to count the number of alive neighbors for a given cell
int countNeighbors(Cell *grid, int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int neighborX = x + i;
            int neighborY = y + j;
            if ((neighborX >= 0 && neighborX < HEIGHT) &&
                (neighborY >= 0 && neighborY < WIDTH) &&
                (grid[neighborX*WIDTH + neighborY].state == ALIVE)) {
                count++;
            }
        }
    }
    return count - (grid[x*WIDTH + y].state == ALIVE); // Subtract self
}

// Function to update the grid according to Game of Life rules
void evolveGrid(Cell *grid) {
    Cell *newGrid = (Cell *)malloc(HEIGHT*WIDTH*sizeof(Cell));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(grid, i, j);
            if (grid[i*WIDTH + j].state == ALIVE) {
                newGrid[i*WIDTH + j].state = (neighbors < 2 || neighbors > 3)? DEAD : ALIVE;
            } else {
                newGrid[i*WIDTH + j].state = (neighbors == 3)? ALIVE : DEAD;
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i*WIDTH + j] = newGrid[i*WIDTH + j];
        }
    }
    free(newGrid);
}

// Function to print the current state of the grid
void printGrid(Cell *grid) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i*WIDTH + j].state == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    Cell *grid = (Cell *)malloc(HEIGHT*WIDTH*sizeof(Cell));
    initGrid(grid);
    for (int i = 0; i < GENERATIONS; i++) {
        printGrid(grid);
        evolveGrid(grid);
    }
    free(grid);
    return 0;
}