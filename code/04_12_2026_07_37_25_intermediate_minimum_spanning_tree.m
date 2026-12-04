% Minimum Spanning Tree using Kruskal's Algorithm
% Author: Your Name

% Import necessary libraries
import graph.*;

% Define the graph structure
struct Graph
    vertices
    edges
end

% Function to find the minimum spanning tree using Kruskal's algorithm
function [mst, weight] = kruskal(graph)
    % Initialize MST and total weight
    mst = [];
    weight = 0;
    
    % Sort all edges in non-decreasing order of their weights
    edges = sort(graph.edges, 'weight');
    
    % Create a disjoint set to keep track of connected components
    parent = ones(size(graph.vertices)) * -1;
    rank = zeros(size(graph.vertices));
    
    % Function to find the root of a node in the disjoint set
    function parent_node = find(parent, node)
        if parent(node) < 0
            return node;
        end
        parent_node = find(parent, parent(node));
    end
    
    % Function to union two nodes in the disjoint set
    function union(parent, rank, node1, node2)
        root1 = find(parent, node1);
        root2 = find(parent, node2);
        
        if root1 ~= root2
            if rank(root1) < rank(root2)
                parent(root1) = root2;
            elseif rank(root1) > rank(root2)
                parent(root2) = root1;
            else
                parent(root2) = root1;
                rank(root1) = rank(root1) + 1;
            end
        end
    end
    
    % Iterate through all edges and add them to the MST if they don't form a cycle
    for edge = edges(:)'
        node1 = edge(1);
        node2 = edge(2);
        
        if find(parent, node1) ~= find(parent, node2)
            mst(end+1,:) = [node1 node2];
            weight = weight + edge(3);
            union(parent, rank, node1, node2);
        end
    end
end

% Synthetic graph data
vertices = {'A', 'B', 'C', 'D', 'E'};
edges = {{'A', 'B', 2}, {'A', 'C', 3}, {'B', 'C', 1}, {'B', 'D', 4}, {'C', 'D', 5}, {'C', 'E', 6}, {'D', 'E', 7}};
graph = Graph(vertices, edges);

% Find the minimum spanning tree
[mst, weight] = kruskal(graph);

% Print the result
fprintf('Minimum Spanning Tree:\n');
for edge = mst(:)'
    fprintf(['%s -- %s (weight: %d)\n'], edge(1), edge(2), 2); % Replace with actual weights from edges array
end

fprintf('\nTotal weight of MST: %d\n', weight);