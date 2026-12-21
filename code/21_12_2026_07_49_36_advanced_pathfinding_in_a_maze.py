import heapq
import random
from collections import deque

class Node:
    def __init__(self, x, y):
        self.x = x
        self.y = y
        self.g = float('inf')  # distance from start
        self.h = 0  # heuristic cost to goal
        self.f = float('inf')  # total cost (g + h)
        self.parent = None

    def __lt__(self, other):
        return self.f < other.f


class Maze:
    def __init__(self, width=10, height=10):
        self.width = width
        self.height = height
        self.grid = [['WALL' for _ in range(width)] for _ in range(height)]
        self.start = None
        self.goal = None

    def generate_maze(self):
        for y in range(self.height):
            for x in range(self.width):
                if random.random() < 0.2:  # 20% chance of wall
                    self.grid[y][x] = 'WALL'
                elif (x, y) == (0, 0):  # start node
                    self.start = Node(x, y)
                    self.grid[y][x] = 'START'
                elif (x, y) == (self.width - 1, self.height - 1):  # goal node
                    self.goal = Node(x, y)
                    self.grid[y][x] = 'GOAL'

    def a_star_search(self):
        open_list = []
        heapq.heappush(open_list, self.start)
        came_from = {}
        g_score = {self.start: 0}
        f_score = {self.start: self.start.h}

        while open_list:
            current_node = heapq.heappop(open_list)
            if current_node == self.goal:
                return self.reconstruct_path(came_from, current_node)

            for dx, dy in [(1, 0), (-1, 0), (0, 1), (0, -1)]:
                neighbor_x, neighbor_y = current_node.x + dx, current_node.y + dy
                if (neighbor_x < 0 or neighbor_y < 0 or
                        neighbor_x >= self.width or neighbor_y >= self.height or
                        self.grid[neighbor_y][neighbor_x] == 'WALL'):
                    continue

                new_g_score = g_score[current_node] + 1
                if (neighbor_x, neighbor_y) not in g_score or new_g_score < g_score[(neighbor_x, neighbor_y)]:
                    came_from[(neighbor_x, neighbor_y)] = current_node
                    g_score[(neighbor_x, neighbor_y)] = new_g_score
                    f_score[(neighbor_x, neighbor_y)] = new_g_score + self.heuristic(neighbor_x, neighbor_y)
                    heapq.heappush(open_list, Node(neighbor_x, neighbor_y))

        return None

    def reconstruct_path(self, came_from, current_node):
        total_path = [current_node]
        while current_node in came_from:
            current_node = came_from[current_node]
            total_path.insert(0, current_node)
        return total_path

    def heuristic(self, x, y):
        # Manhattan distance heuristic
        return abs(x - self.goal.x) + abs(y - self.goal.y)

    def print_maze(self):
        for row in self.grid:
            print(' '.join(row))

    def solve_maze(self):
        self.generate_maze()
        path = self.a_star_search()
        if path is None:
            print("No path found!")
        else:
            self.print_maze()
            print("Path:", ' -> '.join(f"({node.x}, {node.y})" for node in path))

if __name__ == '__main__':
    maze = Maze()
    maze.solve_maze()