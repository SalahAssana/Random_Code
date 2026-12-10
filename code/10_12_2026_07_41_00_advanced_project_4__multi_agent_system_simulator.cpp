#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <unordered_map>
#include <algorithm>

using namespace std;

// Agent structure
struct Agent {
    int id;
    pair<int, int> position; // (x, y) coordinates
    pair<int, int> target; // (x, y) target position
};

class Maze {
public:
    Maze(int width, int height) : width(width), height(height) {}

    bool isValidPosition(pair<int, int> pos) {
        return pos.first >= 0 && pos.first < width &&
               pos.second >= 0 && pos.second < height;
    }

    void addAgent(Agent& agent) {
        agents.push_back(&agent);
    }

    void moveAgents() {
        for (auto agent : agents) {
            // Move the agent towards its target
            int dx = agent->target.first - agent->position.first;
            int dy = agent->target.second - agent->position.second;

            if (abs(dx) > 0 && abs(dy) > 0) {
                int xStep = (dx > 0) ? 1 : ((dx < 0) ? -1 : 0);
                int yStep = (dy > 0) ? 1 : ((dy < 0) ? -1 : 0);

                if (isValidPosition({agent->position.first + xStep, agent->position.second})) {
                    agent->position = {agent->position.first + xStep, agent->position.second};
                }
                if (isValidPosition({agent->position.first, agent->position.second + yStep})) {
                    agent->position = {agent->position.first, agent->position.second + yStep};
                }

            } else if (abs(dx) > 0) {
                int xStep = (dx > 0) ? 1 : ((dx < 0) ? -1 : 0);

                if (isValidPosition({agent->position.first + xStep, agent->position.second})) {
                    agent->position = {agent->position.first + xStep, agent->position.second};
                }
            } else if (abs(dy) > 0) {
                int yStep = (dy > 0) ? 1 : ((dy < 0) ? -1 : 0);

                if (isValidPosition({agent->position.first, agent->position.second + yStep})) {
                    agent->position = {agent->position.first, agent->position.second + yStep};
                }
            }

            // Check if the agent has reached its target
            if (agent->position == agent->target) {
                cout << "Agent " << agent->id << " has reached its target!" << endl;
                agents.erase(remove(agents.begin(), agents.end(), agent), agents.end());
            }
        }
    }

private:
    int width;
    int height;
    vector<Agent*> agents;
};

int main() {
    Maze maze(10, 5);

    // Add agents to the maze
    Agent agent1{1, {0, 0}, {9, 4}};
    Agent agent2{2, {8, 3}, {7, 1}};
    Agent agent3{3, {6, 2}, {5, 0}};

    maze.addAgent(agent1);
    maze.addAgent(agent2);
    maze.addAgent(agent3);

    // Simulate the agents moving
    for (int i = 0; i < 10; i++) {
        maze.moveAgents();
        cout << "Iteration: " << i << endl;
        for (auto agent : maze.agents) {
            cout << "Agent " << agent->id << ": Position - (" << agent->position.first << ", " << agent->position.second << ") Target - (" << agent->target.first << ", " << agent->target.second << ")" << endl;
        }
        cout << endl;
    }

    return 0;
}