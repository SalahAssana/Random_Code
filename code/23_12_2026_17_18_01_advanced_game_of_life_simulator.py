import numpy as np
from copy import deepcopy

class GameOfLife:
    def __init__(self, width=20, height=20):
        self.width = width
        self.height = height
        self.board = np.zeros((height, width), dtype=int)

    def set_initial_state(self, state):
        for i in range(len(state)):
            for j in range(len(state[i])):
                if state[i][j] == 1:
                    self.board[i][j] = 1

    def count_neighbors(self, x, y):
        count = 0
        for i in range(-1, 2):
            for j in range(-1, 2):
                if (i == 0 and j == 0) or i + x < 0 or j + y < 0 or i + x >= self.height or j + y >= self.width:
                    continue
                count += self.board[i + x][j + y]
        return count

    def next_generation(self):
        new_board = deepcopy(self.board)
        for i in range(self.height):
            for j in range(self.width):
                live_neighbors = self.count_neighbors(i, j)
                if self.board[i][j] == 1:
                    if live_neighbors < 2 or live_neighbors > 3:
                        new_board[i][j] = 0
                else:
                    if live_neighbors == 3:
                        new_board[i][j] = 1
        self.board = new_board

    def print_board(self):
        for i in range(self.height):
            row = ""
            for j in range(self.width):
                if self.board[i][j] == 0:
                    row += " "
                else:
                    row += "*"
            print(row)

def main():
    game = GameOfLife()
    state = [[1, 1, 0, 1, 1],
             [1, 0, 0, 0, 1],
             [0, 1, 1, 1, 0],
             [0, 0, 1, 1, 0],
             [1, 1, 0, 1, 1]]
    game.set_initial_state(state)
    for _ in range(10):
        game.print_board()
        game.next_generation()

if __name__ == '__main__':
    main()