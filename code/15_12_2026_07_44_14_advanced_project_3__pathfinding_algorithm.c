#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a node structure to represent vertices in the graph
typedef struct Node {
    int id;
    int distance;
    int predecessor_id;
} Node;

// Function to initialize a node with its ID and infinite distance
Node* init_node(int id) {
    Node* node = (Node*) malloc(sizeof(Node));
    node->id = id;
    node->distance = INT_MAX; // Initialize as infinity
    node->predecessor_id = -1;
    return node;
}

// Function to print the graph and its shortest distances
void print_graph(Node** nodes, int num_nodes) {
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d: Distance = %d, Predecessor = %d\n", nodes[i]->id, nodes[i]->distance, nodes[i]->predecessor_id);
    }
}

// Function to implement Dijkstra's algorithm
void dijkstra(Node** nodes, int start_node, Node** shortest_paths) {
    // Initialize the starting node with a distance of 0
    nodes[start_node]->distance = 0;
    
    for (int i = 1; i < INT_MAX; i++) {
        int min_distance = INT_MAX;
        int next_node_id = -1;
        
        for (int j = 0; j < num_nodes; j++) {
            if (nodes[j]->distance == i) {
                // Update the node with the minimum distance
                if (i + nodes[j]->distance < min_distance) {
                    min_distance = i + nodes[j]->distance;
                    next_node_id = j;
                }
            }
        }
        
        // Relax the edges from the node with the minimum distance
        for (int k = 0; k < num_nodes; k++) {
            if (nodes[next_node_id]->id == nodes[k]->id) continue;
            
            int new_distance = min_distance + nodes[k]->distance;
            
            if (new_distance < nodes[k]->distance) {
                nodes[k]->distance = new_distance;
                nodes[k]->predecessor_id = next_node_id;
            }
        }
    }
}

// Function to implement A* algorithm
void a_star(Node** nodes, int start_node, Node** shortest_paths) {
    // Initialize the starting node with a distance of 0
    nodes[start_node]->distance = 0;
    
    for (int i = 1; i < INT_MAX; i++) {
        int min_distance = INT_MAX;
        int next_node_id = -1;
        
        for (int j = 0; j < num_nodes; j++) {
            if (nodes[j]->distance == i) {
                // Update the node with the minimum distance
                if (i + nodes[j]->distance < min_distance) {
                    min_distance = i + nodes[j]->distance;
                    next_node_id = j;
                }
            }
        }
        
        // Relax the edges from the node with the minimum distance
        for (int k = 0; k < num_nodes; k++) {
            if (nodes[next_node_id]->id == nodes[k]->id) continue;
            
            int new_distance = min_distance + nodes[k]->distance;
            
            if (new_distance < nodes[k]->distance) {
                nodes[k]->distance = new_distance;
                nodes[k]->predecessor_id = next_node_id;
            }
        }
    }
}

int main() {
    // Define the number of nodes in the graph
    int num_nodes = 5;
    
    // Initialize the nodes with their IDs and infinite distances
    Node** nodes = (Node**) malloc(num_nodes * sizeof(Node*));
    for (int i = 0; i < num_nodes; i++) {
        nodes[i] = init_node(i);
    }
    
    // Define the graph edges as an adjacency list
    int graph[num_nodes][num_nodes] = {
        {0, 1, 3, 4},
        {2, 3},
        {1, 2},
        {4, 1},
        {3}
    };
    
    // Implement Dijkstra's algorithm
    dijkstra(nodes, 0, nodes);
    
    // Print the shortest distances and predecessor nodes
    print_graph(nodes, num_nodes);
    
    return 0;
}