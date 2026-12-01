import random

class TicTacToe:
    def __init__(self):
        self.board = [[' ' for _ in range(3)] for _ in range(3)]
        self.current_player = 'X'

    def print_board(self):
        for row in self.board:
            print(' | '.join(row))
            print()

    def check_win(self):
        for i in range(3):
            if self.board[i][0] == self.board[i][1] == self.board[i][2] != ' ':
                return True
            if self.board[0][i] == self.board[1][i] == self.board[2][i] != ' ':
                return True
        if self.board[0][0] == self.board[1][1] == self.board[2][2] != ' ':
            return True
        if self.board[0][2] == self.board[1][1] == self.board[2][0] != ' ':
            return True
        return False

    def minimax(self, depth, is_maximizing):
        if self.check_win():
            if self.current_player == 'X':
                return -10 + depth
            else:
                return 10 - depth
        elif all(cell != ' ' for row in self.board for cell in row):
            return 0

        moves = [(i, j) for i in range(3) for j in range(3) if self.board[i][j] == ' ']
        random.shuffle(moves)
        scores = []
        for move in moves:
            self.board[move[0]][move[1]] = 'O' if is_maximizing else 'X'
            score = self.minimax(depth + 1, not is_maximizing)
            self.board[move[0]][move[1]] = ' '
            scores.append(score)
        return max(scores) if is_maximizing else min(scores)

    def ai_move(self):
        best_score = -1000
        best_move = None
        for i in range(3):
            for j in range(3):
                if self.board[i][j] == ' ':
                    self.board[i][j] = 'O'
                    score = self.minimax(0, False)
                    self.board[i][j] = ' '
                    if score > best_score:
                        best_score = score
                        best_move = (i, j)
        return best_move

    def play(self):
        while True:
            print("Current player:", self.current_player)
            self.print_board()
            if self.current_player == 'X':
                move = input("Enter your move (row and column number separated by space): ")
                row, col = map(int, move.split())
                if self.board[row][col] != ' ':
                    print("Invalid move! Try again.")
                    continue
                self.board[row][col] = 'X'
            else:
                move = self.ai_move()
                self.board[move[0]][move[1]] = 'O'
            if self.check_win():
                self.print_board()
                print("Player", self.current_player, "wins!")
                break

if __name__ == '__main__':
    game = TicTacToe()
    game.play()