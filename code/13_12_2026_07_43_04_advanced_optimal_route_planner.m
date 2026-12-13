% Optimal Route Planner in MATLAB
classdef OptimalRoutePlanner
    methods
        function obj = OptimalRoutePlanner(numNodes)
            % Initialize adjacency matrix and distances
            obj.adjMatrix = zeros(numNodes, numNodes);
            obj.distances = inf * ones(1, numNodes);
            obj.prevNodes = -1 * ones(1, numNodes);
            obj.visited = false * ones(1, numNodes);
        end
        
        function shortestDist = dijkstraAlgorithm(obj, startNode, endNode)
            % Set distance of start node to 0
            obj.distances(startNode) = 0;
            
            while ~obj.visited(endNode)
                % Find the unvisited node with the smallest distance
                [minDist, minIndex] = min(obj.distances(~obj.visited));
                currentNode = find(obj.distances == minDist);
                currentNode = currentNode(1);
                
                obj.visited(currentNode) = true;
                
                % Update distances of neighboring nodes
                for i = 1:obj.adjMatrix(:, currentNode)
                    neighborIndex = find(i == obj.adjMatrix(: , :));
                    if ~obj.visited(neighborIndex)
                        newDist = minDist + i;
                        if newDist < obj.distances(neighborIndex)
                            obj.distances(neighborIndex) = newDist;
                            obj.prevNodes(neighborIndex) = currentNode;
                        end
                    end
                end
            end
            
            % Build the shortest path by backtracking from endNode to startNode
            shortestPath = [endNode];
            while obj.prevNodes(endNode) ~= -1
                endNode = obj.prevNodes(endNode);
                shortestPath([1, length(shortestPath) + 1]) = endNode;
            end
            
            % Return the shortest distance and path
            shortestDist = obj.distances(endNode);
            obj.shortestPath = fliplr(shortestPath);
        end
        
    end
    
end

% Test the OptimalRoutePlanner class
numNodes = 6;  % Number of nodes in the graph
obj = OptimalRoutePlanner(numNodes);

obj.adjMatrix(1, 2) = 4;
obj.adjMatrix(1, 3) = 8;
obj.adjMatrix(2, 3) = 2;
obj.adjMatrix(2, 5) = 10;
obj.adjMatrix(3, 5) = 6;
obj.adjMatrix(4, 5) = 14;
obj.adjMatrix(4, 6) = 2;
obj.adjMatrix(5, 6) = 1;

startNode = 1;
endNode = 6;

[shortestDist, shortestPath] = obj.dijkstraAlgorithm(startNode, endNode);

fprintf('The shortest distance from node %d to node %d is %d.\n', startNode, endNode, shortestDist);
fprintf('The shortest path is: ');
for i = 1:length(shortestPath)
    fprintf('%d ', shortestPath(i));
end
fprintf('\n');