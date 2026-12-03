#include <iostream>
#include <queue>
#include <vector>
#include <utility>
#include <algorithm>

using namespace std;

// Define a struct to represent a grid cell
struct Cell {
    int x;
    int y;
    int cost;
    Cell* parent;
};

// Function to calculate the Manhattan distance between two cells
int manhattanDistance(const Cell& start, const Cell& goal) {
    return abs(start.x - goal.x) + abs(start.y - goal.y);
}

// Function to check if a cell is within the grid boundaries
bool isValidCell(int x, int y, int gridSize) {
    return (x >= 0 && x < gridSize) && (y >= 0 && y < gridSize);
}

// A* search algorithm
vector<pair<int, int>> aStarSearch(const vector<vector<Cell>>& grid, Cell start, Cell goal) {
    priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> queue;
    queue.push({0, {start.x, start.y}});
    vector<vector<bool>> visited(grid.size(), vector<bool>(grid[0].size()));
    visited[start.x][start.y] = true;

    while (!queue.empty()) {
        auto current = queue.top();
        queue.pop();

        if (current.second == goal.x && current.second == goal.y) {
            // Reconstruct the path
            vector<pair<int, int>> path;
            while (current.first > 0) {
                path.push_back({current.second, current.second});
                if (grid[current.second][current.second].parent != nullptr)
                    current = {grid[current.second][current.second].cost, grid[current.second][current.second].parent->x};
                else
                    break;
            }
            reverse(path.begin(), path.end());
            return path;
        }

        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                int newX = current.second.first + dx;
                int newY = current.second.second + dy;

                if (isValidCell(newX, newY, grid.size()) && !visited[newX][newY]) {
                    int newCost = current.first + manhattanDistance({newX, newY}, goal);
                    queue.push({newCost, {newX, newY}});
                    visited[newX][newY] = true;
                }
            }
        }
    }

    // If no path is found
    return {};
}

int main() {
    int gridSize = 10;
    vector<vector<Cell>> grid(gridSize, vector<Cell>(gridSize));

    for (int i = 0; i < gridSize; i++) {
        for (int j = 0; j < gridSize; j++) {
            if (i == 5 && j > 3) {
                grid[i][j].cost = -1;
                grid[i][j].parent = nullptr;
            } else {
                grid[i][j].cost = 1;
                grid[i][j].parent = &grid[i][j];
            }
        }
    }

    Cell startCell = {0, 0};
    Cell goalCell = {9, 8};

    vector<pair<int, int>> path = aStarSearch(grid, startCell, goalCell);

    if (!path.empty()) {
        cout << "Path found: ";
        for (auto& cell : path) {
            cout << "(" << cell.first << ", " << cell.second << ") ";
        }
        cout << endl;
    } else {
        cout << "No path found." << endl;
    }

    return 0;
}