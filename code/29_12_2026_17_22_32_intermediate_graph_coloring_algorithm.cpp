#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Structure to represent a graph edge
struct Edge {
    int u;
    int v;
};

// Function to find an available color for node u
int findAvailableColor(const vector<int>& colors, const vector<vector<bool>>& adjacencyList, int u) {
    for (int c = 0; c < 5; ++c) {
        bool validColor = true;
        for (const auto& neighbor : adjacencyList[u]) {
            if (colors[neighbor] == c) {
                validColor = false;
                break;
            }
        }
        if (validColor) {
            return c;
        }
    }
    // No available color found
    return -1;
}

// Function to solve the graph coloring problem using backtracking
int graphColoring(const vector<Edge>& edges, const vector<vector<bool>>& adjacencyList) {
    int n = edges.size();
    vector<int> colors(n, -1); // Initialize all nodes with no color

    for (int u = 0; u < n; ++u) {
        if (colors[u] == -1) { // If node has no color
            for (int c = 0; c < 5; ++c) { // Try each possible color
                bool validColor = true;
                for (const auto& neighbor : adjacencyList[u]) {
                    if (colors[neighbor] == c) {
                        validColor = false;
                        break;
                    }
                }
                if (validColor) { // If the color is valid
                    colors[u] = c; // Assign the color to node u
                    for (const auto& edge : edges) {
                        if (edge.u == u && edge.v != -1) { // Update the color of neighbor nodes
                            edge.v = colors[edge.v];
                        } else if (edge.v == u && edge.u != -1) {
                            edge.u = colors[edge.u];
                        }
                    }
                    int chromaticNumber = 0;
                    for (const auto& node : colors) {
                        chromaticNumber = max(chromaticNumber, node);
                    }
                    return chromaticNumber + 1; // Return the chromatic number
                }
            }
        }
    }
    // No solution found
    return -1;
}

int main() {
    vector<Edge> edges = {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}};
    vector<vector<bool>> adjacencyList(5, vector<bool>(5));
    for (const auto& edge : edges) {
        adjacencyList[edge.u][edge.v] = true;
        adjacencyList[edge.v][edge.u] = true; // For undirected graph
    }

    int chromaticNumber = graphColoring(edges, adjacencyList);
    cout << "Chromatic Number: " << chromaticNumber << endl;

    return 0;
}