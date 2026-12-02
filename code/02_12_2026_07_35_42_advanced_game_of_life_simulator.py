from copy import deepcopy
import numpy as np

class Cell:
    def __init__(self, alive=False):
        self.alive = alive

    def __str__(self):
        return "Alive" if self.alive else "Dead"

    def next_state(self, neighbors):
        if not self.alive and sum(1 for neighbor in neighbors if neighbor) == 3:
            return True
        if self.alive and (sum(1 for neighbor in neighbors if neighbor) < 2 or sum(1 for neighbor in neighbors if neighbor) > 3):
            return False
        return self.alive


class Grid:
    def __init__(self, shape=(100, 100)):
        self.shape = shape
        self.cells = [[Cell() for _ in range(shape[1])] for _ in range(shape[0])]

    def count_neighbors(self, x, y):
        neighbors = []
        for i in range(-1, 2):
            for j in range(-1, 2):
                if abs(i) == abs(j):
                    continue
                nx, ny = (x + i) % self.shape[0], (y + j) % self.shape[1]
                neighbors.append(self.cells[nx][ny].alive)
        return neighbors

    def next_generation(self):
        new_grid = Grid(shape=self.shape)
        for x in range(self.shape[0]):
            for y in range(self.shape[1]):
                new_grid.cells[x][y].alive = self.cells[x][y].next_state(self.count_neighbors(x, y))
        self.cells = deepcopy(new_grid.cells)

    def print_grid(self):
        for row in self.cells:
            print(" ".join(str(cell) for cell in row))

def main():
    grid = Grid()
    np.random.seed(0)
    for x in range(grid.shape[0]):
        for y in range(grid.shape[1]):
            grid.cells[x][y].alive = np.random.choice([True, False], p=[0.5, 0.5])
    for _ in range(10):
        print("Generation #{}:".format(_))
        grid.print_grid()
        grid.next_generation()
        print()

if __name__ == '__main__':
    main()