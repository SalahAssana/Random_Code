# Simulating a Chess Game
import random

class Piece:
    def __init__(self, color, type):
        self.color = color
        self.type = type

class Pawn(Piece):
    def __init__(self, color):
        super().__init__(color, 'Pawn')

class Knight(Piece):
    def __init__(self, color):
        super().__init__(color, 'Knight')

class Bishop(Piece):
    def __init__(self, color):
        super().__init__(color, 'Bishop')

class Rook(Piece):
    def __init__(self, color):
        super().__init__(color, 'Rook')

class Queen(Piece):
    def __init__(self, color):
        super().__init__(color, 'Queen')

class King(Piece):
    def __init__(self, color):
        super().__init__(color, 'King')

class Board:
    def __init__(self):
        self.board = [[None for _ in range(8)] for _ in range(8)]
        self.initialize_board()

    def initialize_board(self):
        for i in range(8):
            if i < 3:
                for j in range(8):
                    if (i+j) % 2 == 1:
                        self.board[i][j] = Pawn('white')
            elif i > 4:
                for j in range(8):
                    if (i+j) % 2 == 0:
                        self.board[i][j] = Pawn('black')

        self.board[0][0] = Rook('white')
        self.board[0][1] = Knight('white')
        self.board[0][2] = Bishop('white')
        self.board[0][3] = Queen('white')
        self.board[0][4] = King('white')
        self.board[0][5] = Bishop('white')
        self.board[0][6] = Knight('white')
        self.board[0][7] = Rook('white')

        self.board[7][0] = Rook('black')
        self.board[7][1] = Knight('black')
        self.board[7][2] = Bishop('black')
        self.board[7][3] = Queen('black')
        self.board[7][4] = King('black')
        self.board[7][5] = Bishop('black')
        self.board[7][6] = Knight('black')
        self.board[7][7] = Rook('black')

    def print_board(self):
        for row in self.board:
            for piece in row:
                if piece is None:
                    print('-', end=' ')
                else:
                    print(piece.color + piece.type, end=' ')
            print()

def check_mate(board):
    # Check if king is under attack
    for i in range(8):
        for j in range(8):
            if board[i][j] and board[i][j].color != 'white' and isinstance(board[i][j], King):
                return True

    # Check if king has no escape moves
    for i in range(8):
        for j in range(8):
            if board[i][j] and board[i][j].color == 'white':
                valid_moves = get_valid_moves(board, (i, j))
                if not any(get_move(board, move) is None for move in valid_moves):
                    return False
    return True

def get_valid_moves(board, position):
    # Get all possible moves from a given position
    x, y = position
    valid_moves = []
    pieces_to_capture = []

    # Check horizontal moves
    for i in range(1, 8):
        if x+i < 8 and isinstance(board[x+i][y], Piece) and board[x+i][y].color != 'white':
            return [(x+i, y)]
        elif x+i == 7:
            valid_moves.append((7, y))

    # Check vertical moves
    for i in range(1, 8):
        if y+i < 8 and isinstance(board[x][y+i], Piece) and board[x][y+i].color != 'white':
            return [(x, y+i)]
        elif y+i == 7:
            valid_moves.append((x, 7))

    # Check diagonal moves
    for i in range(1, 8):
        if x+i < 8 and y+i < 8 and isinstance(board[x+i][y+i], Piece) and board[x+i][y+i].color != 'white':
            return [(x+i, y+i)]
        elif x+i == 7 or y+i == 7:
            valid_moves.append((min(x+i, 7), min(y+i, 7)))

    # Check other moves
    if isinstance(board[x][y], Pawn) and board[x][y].color == 'white' and x == 1:  # En passant for pawns
        return [(2, y)]
    elif isinstance(board[x][y], Pawn) and board[x][y].color == 'black' and x == 6:  # En passant for pawns
        return [(5, y)]

    return valid_moves

def get_move(board, move):
    # Perform a given move on the board
    x1, y1 = move[0], move[1]
    if isinstance(board[x1][y1], Pawn) and x1 == 1:
        if y1 > 0 and y1 < 7:  # Pawn promotion
            return (x1, 6), 'Queen'

    board[x1][y1] = None
    if move[0] - x1 > 0:
        for i in range(1, move[0]-x1+1):
            board[i][y1] = None
    elif move[0] - x1 < 0:
        for i in range(move[0]-x1-1, -1, -1):
            board[i][y1] = None

    return (move[0], move[1]), 'Queen' if isinstance(board[move[0]][move[1]], Pawn) else board[move[0]][move[1]].type

if __name__ == '__main__':
    board = Board()
    while True:
        board.print_board()
        x, y = int(input("Enter the x-coordinate of your move: ")), int(input("Enter the y-coordinate of your move: "))
        if isinstance(board[x][y], Piece) and board[x][y].color == 'white':
            valid_moves = get_valid_moves(board, (x, y))
            print("Valid moves:")
            for move in valid_moves:
                print(move)
            chosen_move = int(input("Choose a move by entering its index: "))
            new_position, piece_type = get_move(board, valid_moves[chosen_move])
            board[x][y] = None
            if check_mate(board):
                print("Checkmate! Game over.")
                break