% Pathfinding Visualizer
%
% This program visualizes the execution of different pathfinding algorithms,
% such as Dijkstra's and A*.

% Import necessary packages
import graphics.*

% Define the structure for a node in the graph
struct Node
    x, y;  % coordinates
    neighbors;  % list of neighboring nodes
end

% Define the function to generate a random grid
function [grid, start, goal] = generateGrid(size)
    grid = zeros(size, size);
    
    % Choose a random start and goal node
    start_x = randi([1, size], 1);
    start_y = randi([1, size], 1);
    goal_x = randi([1, size], 1);
    while goal_x == start_x || goal_y == start_y
        goal_y = randi([1, size], 1);
    end
    
    % Assign the nodes to the grid
    for i = 1:size
        for j = 1:size
            if i == start_x && j == start_y
                grid(i, j) = 2;  % Start node
            elseif i == goal_x && j == goal_y
                grid(i, j) = 3;  % Goal node
            else
                grid(i, j) = 1;  % Empty space
            end
        end
    end
    
    start = [start_x, start_y];
    goal = [goal_x, goal_y];
end

% Define the function to visualize a path
function [] = visualizePath(grid, path)
    for i = 1:length(path) - 1
        start_node = path(i);
        end_node = path(i + 1);
        
        % Draw a line between the two nodes
        plot([start_node(1), end_node(1)], [start_node(2), end_node(2)], 'Color', 'blue');
    end
    
    pause;  % Pause to view the path
end

% Define the function to run Dijkstra's algorithm
function [path] = dijkstra(grid, start)
    num_nodes = size(grid, 1) * size(grid, 2);
    distances = inf(num_nodes, 1);
    previous = -ones(num_nodes, 1);
    
    % Initialize the distance and previous node for the start node
    index = sub2ind(size(grid), start(2), start(1));
    distances(index) = 0;
    previous(index) = NaN;
    
    while any(distances > 0)
        % Find the node with the smallest distance that has not been visited
        [min_dist, min_index] = min(distances);
        current_node = index2sub(min_index, size(grid));
        
        % Mark the current node as visited
        distances(min_index) = inf;
        
        % Update the distances and previous nodes for the neighbors of the current node
        for i = 1:length(current_node)
            neighbor_x = current_node(i)(1);
            neighbor_y = current_node(i)(2);
            
            if grid(neighbor_y, neighbor_x) == 1
                index = sub2ind(size(grid), neighbor_y, neighbor_x);
                distance = distances(min_index) + 1;
                
                % Update the distance and previous node for the neighbor
                if distance < distances(index)
                    distances(index) = distance;
                    previous(index) = current_node(i);
                end
            end
        end
    end
    
    % Reconstruct the path from the goal node to the start node
    path = [start; fliplr(previous(sub2ind(size(grid), goal(2), goal(1))))];
end

% Define the function to run A* algorithm
function [path] = aStar(grid, start, goal)
    num_nodes = size(grid, 1) * size(grid, 2);
    distances = inf(num_nodes, 1);
    previous = -ones(num_nodes, 1);
    
    % Initialize the distance and previous node for the start node
    index = sub2ind(size(grid), start(2), start(1));
    distances(index) = 0;
    previous(index) = NaN;
    
    while any(distances > 0)
        % Find the node with the smallest estimated total cost that has not been visited
        [min_dist, min_index] = min(distances + abs(sub2ind(size(grid), goal(2), goal(1)) - index));
        current_node = index2sub(min_index, size(grid));
        
        % Mark the current node as visited
        distances(min_index) = inf;
        
        % Update the distances and previous nodes for the neighbors of the current node
        for i = 1:length(current_node)
            neighbor_x = current_node(i)(1);
            neighbor_y = current_node(i)(2);
            
            if grid(neighbor_y, neighbor_x) == 1
                index = sub2ind(size(grid), neighbor_y, neighbor_x);
                distance = distances(min_index) + 1;
                
                % Update the distance and previous node for the neighbor
                if distance < distances(index)
                    distances(index) = distance;
                    previous(index) = current_node(i);
                end
            end
        end
    end
    
    % Reconstruct the path from the goal node to the start node
    path = [start; fliplr(previous(sub2ind(size(grid), goal(2), goal(1))))];
end

% Define the main function
function [] = main()
    % Generate a random grid
    size = 20;
    grid, start, goal = generateGrid(size);
    
    % Run Dijkstra's algorithm
    path_dijkstra = dijkstra(grid, start);
    visualizePath(grid, path_dijkstra);
    
    % Run A* algorithm
    path_aStar = aStar(grid, start, goal);
    visualizePath(grid, path_aStar);
end

% Call the main function
main();