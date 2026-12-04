import numpy as np
import matplotlib.pyplot as plt

class Cell:
    def __init__(self, state):
        self.state = state

    def update(self):
        if self.state == 1 and (self.neighbors.count(1) in [2, 3]):
            return 1
        elif self.state == 0 and self.neighbors.count(1) == 3:
            return 1
        else:
            return 0


class Grid:
    def __init__(self, width, height):
        self.width = width
        self.height = height
        self.cells = [[Cell(np.random.randint(0, 2)) for _ in range(width)] for _ in range(height)]

    def get_cell(self, x, y):
        return self.cells[y][x]

    def set_cell(self, x, y, state):
        self.cells[y][x].state = state

    def update_cells(self):
        new_grid = [[Cell(0) for _ in range(self.width)] for _ in range(self.height)]
        for i in range(self.height):
            for j in range(self.width):
                new_grid[i][j] = Cell(self.get_cell(j, i).update())
        return Grid(self.width, self.height)

    def print_cells(self):
        plt.imshow([[int(cell.state) for cell in row] for row in self.cells], cmap='gray')
        plt.show()


def count_neighbors(grid, x, y):
    neighbors = 0
    for i in range(-1, 2):
        for j in range(-1, 2):
            if (i == 0 and j == 0) or (i + x < 0 or i + x >= grid.width or j + y < 0 or j + y >= grid.height):
                continue
            neighbors += int(grid.get_cell(x + i, y + j).state)
    return neighbors


if __name__ == '__main__':
    grid = Grid(100, 100)
    for _ in range(10):
        grid = grid.update_cells()
        print(f'Generation {_+1}:')
        grid.print_cells()