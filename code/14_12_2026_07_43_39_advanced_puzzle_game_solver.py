class Puzzle:
    def __init__(self, board):
        self.board = board
        self.goal_state = [[1, 2, 3], [4, 5, 6], [7, 8, 0]]

    def is_goal(self):
        return self.board == self.goal_state

    def is_valid_move(self, row, col):
        if (row < 0 or row >= len(self.board) or
            col < 0 or col >= len(self.board[0])):
            return False
        if self.board[row][col] == 0:
            return False
        return True

    def get_empty_tile_pos(self):
        for i in range(len(self.board)):
            for j in range(len(self.board[0])):
                if self.board[i][j] == 0:
                    return (i, j)
        return None

    def slide_tile_up(self, row, col):
        empty_tile_row, empty_tile_col = self.get_empty_tile_pos()
        if row - 1 >= 0 and row - 1 < len(self.board) and \
           col == empty_tile_col and self.is_valid_move(row-1, col):
            temp = self.board[row][col]
            self.board[row][col] = self.board[row-1][col]
            self.board[row-1][col] = temp
            return True
        return False

    def slide_tile_down(self, row, col):
        empty_tile_row, empty_tile_col = self.get_empty_tile_pos()
        if row + 1 < len(self.board) and row + 1 >= 0 and \
           col == empty_tile_col and self.is_valid_move(row+1, col):
            temp = self.board[row][col]
            self.board[row][col] = self.board[row+1][col]
            self.board[row+1][col] = temp
            return True
        return False

    def slide_tile_left(self, row, col):
        empty_tile_row, empty_tile_col = self.get_empty_tile_pos()
        if col - 1 >= 0 and col - 1 < len(self.board[0]) and \
           row == empty_tile_row and self.is_valid_move(row, col-1):
            temp = self.board[row][col]
            self.board[row][col] = self.board[row][col-1]
            self.board[row][col-1] = temp
            return True
        return False

    def slide_tile_right(self, row, col):
        empty_tile_row, empty_tile_col = self.get_empty_tile_pos()
        if col + 1 < len(self.board[0]) and col + 1 >= 0 and \
           row == empty_tile_row and self.is_valid_move(row, col+1):
            temp = self.board[row][col]
            self.board[row][col] = self.board[row][col+1]
            self.board[row][col+1] = temp
            return True
        return False

    def solve_puzzle(self):
        if self.is_goal():
            return "Puzzle is already solved."
        queue = [(self.board, [])]
        while queue:
            board, moves = queue.pop(0)
            for row in range(len(board)):
                for col in range(len(board[0])):
                    if board[row][col] == 0:
                        temp_board = [row[:] for row in board]
                        temp_moves = moves[:]
                        if self.slide_tile_up(row, col):
                            temp_board[row][col], temp_board[row-1][col] = \
                                temp_board[row-1][col], temp_board[row][col]
                            queue.append((temp_board, temp_moves + ["up"]))
                        elif self.slide_tile_down(row, col):
                            temp_board[row][col], temp_board[row+1][col] = \
                                temp_board[row+1][col], temp_board[row][col]
                            queue.append((temp_board, temp_moves + ["down"]))
                        elif self.slide_tile_left(row, col):
                            temp_board[row][col], temp_board[row][col-1] = \
                                temp_board[row][col-1], temp_board[row][col]
                            queue.append((temp_board, temp_moves + ["left"]))
                        elif self.slide_tile_right(row, col):
                            temp_board[row][col], temp_board[row][col+1] = \
                                temp_board[row][col+1], temp_board[row][col]
                            queue.append((temp_board, temp_moves + ["right"]))
            if self.is_goal():
                return "Puzzle solved in {} moves.".format(len(moves))
        return "No solution found."

if __name__ == '__main__':
    puzzle = Puzzle([[2, 8, 3], [1, 5, 4], [7, 0, 6]])
    print(puzzle.solve_puzzle())