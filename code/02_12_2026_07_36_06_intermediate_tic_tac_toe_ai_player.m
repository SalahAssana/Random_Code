% Tic-Tac-Toe AI Player
% Author: [Your Name]

% Define the game board
board = zeros(3, 3);

% Function to print the game board
function printBoard()
    for i = 1:3
        for j = 1:3
            if board(i, j) == 0
                fprintf("- ");
            elseif board(i, j) == 1
                fprintf("X ");
            else
                fprintf("O ");
            end
        end
        fprintf("\n");
    end
end

% Function to check for a win
function result = checkWin(player)
    % Check rows
    for i = 1:3
        if board(i, 1) == player && board(i, 2) == player && board(i, 3) == player
            result = true;
            return;
        end
    end
    
    % Check columns
    for j = 1:3
        if board(1, j) == player && board(2, j) == player && board(3, j) == player
            result = true;
            return;
        end
    end
    
    % Check diagonals
    if board(1, 1) == player && board(2, 2) == player && board(3, 3) == player
        result = true;
        return;
    elseif board(1, 3) == player && board(2, 2) == player && board(3, 1) == player
        result = true;
        return;
    else
        result = false;
    end
end

% Minimax algorithm to determine the best move for the AI player
function bestMove = minimax(player, depth)
    if checkWin(player)
        if player == 1
            -10; % Losing
        else
            10; % Winning
        end
    elseif checkWin(3 - player) % Check for opponent's win
        5; % Draw
    else
        moves = find(board(:) == 0);
        
        if isempty(moves)
            return 0; % Game over, draw
        end
        
        bestMove = -Inf;
        for i = 1:length(moves)
            x = floor((moves(i) - 1) / 3) + 1;
            y = mod(moves(i), 3);
            
            board(x, y) = player;
            moveValue = minimax(3 - player, depth + 1);
            board(x, y) = 0; % Reset the board
            
            if depth == 0 || (player == 2 && moveValue > bestMove) || (player == 1 && moveValue < bestMove)
                bestMove = moveValue;
            end
        end
    end
end

% Main function to play the game
function ticTacToe()
    player = 1; % Start with X
    
    while true
        printBoard();
        
        if player == 1
            % Get user input for X
            x = input("Enter your move (row and column, separated by space): ");
            [x, y] = str2num(x);
            board(x, y) = 1;
        else
            % Make the AI's move using minimax algorithm
            bestMoveValue = -Inf;
            for i = 1:9
                x = floor((i - 1) / 3) + 1;
                y = mod(i, 3);
                
                if board(x, y) == 0
                    board(x, y) = 2;
                    moveValue = minimax(1, 0);
                    board(x, y) = 0; % Reset the board
                    
                    if moveValue > bestMoveValue
                        bestMoveValue = moveValue;
                        [bestX, bestY] = [x, y];
                    end
                end
            end
            
            board(bestX, bestY) = 2;
        end
        
        if checkWin(player)
            printBoard();
            fprintf("Player %d wins!\n", player);
            return;
        elseif all(board(:) ~= 0)
            printBoard();
            fprintf("It's a draw!\n");
            return;
        end
        
        player = 3 - player; % Switch players
    end
end

ticTacToe();