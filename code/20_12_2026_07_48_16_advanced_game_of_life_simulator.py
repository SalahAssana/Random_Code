import numpy as np
import matplotlib.pyplot as plt

class GameOfLife:
    def __init__(self, width, height):
        self.width = width
        self.height = height
        self.board = np.random.choice([0, 1], size=(height, width), p=[0.5, 0.5]).astype(int)

    def count_neighbors(self, row, col):
        neighbors = [(row-1, col-1), (row-1, col), (row-1, col+1),
                     (row, col-1),          (row, col+1),
                     (row+1, col-1), (row+1, col), (row+1, col+1)]
        count = 0
        for r, c in neighbors:
            if 0 <= r < self.height and 0 <= c < self.width and self.board[r][c] == 1:
                count += 1
        return count

    def next_generation(self):
        new_board = np.zeros((self.height, self.width), dtype=int)
        for row in range(self.height):
            for col in range(self.width):
                live_neighbors = self.count_neighbors(row, col)
                if self.board[row][col] == 1:
                    if live_neighbors < 2 or live_neighbors > 3:
                        new_board[row][col] = 0
                    else:
                        new_board[row][col] = 1
                elif live_neighbors == 3:
                    new_board[row][col] = 1
        self.board = new_board

    def visualize(self, generations):
        fig, ax = plt.subplots()
        ax.imshow(self.board)
        plt.show()

        for _ in range(generations):
            self.next_generation()
            self.visualize(0)

if __name__ == '__main__':
    game = GameOfLife(100, 100)
    game.visualize(30)