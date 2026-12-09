% Game of Life Script
%
% This script implements the Game of Life simulation using cellular automata.

function game_of_life(board)
    % Check if the board is empty
    if isempty(board)
        error('Board cannot be empty');
    end
    
    % Get the dimensions of the board
    [rows, cols] = size(board);
    
    % Initialize a new board with zeros
    new_board = zeros(rows, cols);
    
    % Iterate over each cell in the board
    for i = 1:rows
        for j = 1:cols
            % Calculate the number of live neighbors
            live_neighbors = count_live_neighbors(board, i, j);
            
            % Apply the game rules
            if board(i, j) == 1 && (live_neighbors < 2 || live_neighbors > 3)
                new_board(i, j) = 0;
            elseif board(i, j) == 0 && live_neighbors == 3
                new_board(i, j) = 1;
            else
                new_board(i, j) = board(i, j);
            end
        end
    end
    
    % Update the original board
    board = new_board;
end

function count = count_live_neighbors(board, row, col)
    % Count the number of live neighbors for a given cell
    count = 0;
    
    % Iterate over each neighbor in all eight directions
    for i = -1:2
        for j = -1:2
            if abs(i) + abs(j) ~= 0
                % Calculate the neighbor's coordinates
                neighbor_row = row + i;
                neighbor_col = col + j;
                
                % Check if the neighbor is within the board boundaries
                if (neighbor_row >= 1 && neighbor_row <= size(board, 1)) ...
                        && (neighbor_col >= 1 && neighbor_col <= size(board, 2))
                    % If the neighbor is live, increment the count
                    if board(neighbor_row, neighbor_col) == 1
                        count = count + 1;
                    end
                end
            end
        end
    end
end

% Initialize a random game board
board = randi([0 1], 10, 10);

% Run the game for 10 generations
for i = 1:10
    board = game_of_life(board);
    
    % Print the current state of the board
    fprintf('Generation %d:\n', i);
    disp(board);
end