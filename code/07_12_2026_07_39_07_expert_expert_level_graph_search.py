#!/usr/bin/env python3
# coding=utf8
import heapq
from collections import defaultdict

class Node:
    def __init__(self, name):
        self.name = name
        self.visited = False
        self.distance = float('inf')
        self.previous = None
        self.heuristic = 0

class Graph:
    def __init__(self):
        self.nodes = {}

    def add_node(self, node):
        self.nodes[node.name] = node

    def dijkstra(self, start, end):
        queue = []
        heapq.heappush(queue, (0, start))
        start.distance = 0
        while queue:
            current_distance, current_node_name = heapq.heappop(queue)
            if current_node_name == end:
                break
            for neighbor in self.nodes[current_node_name].edges:
                distance = current_distance + 1
                if distance < self.nodes[neighbor].distance:
                    self.nodes[neighbor].distance = distance
                    self.nodes[neighbor].previous = current_node_name
                    heapq.heappush(queue, (distance, neighbor))
        return self.reconstruct_path(end)

    def a_star(self, start, end):
        queue = []
        heapq.heappush(queue, (0, start))
        start.distance = 0
        while queue:
            current_distance, current_node_name = heapq.heappop(queue)
            if current_node_name == end:
                break
            for neighbor in self.nodes[current_node_name].edges:
                distance = current_distance + 1
                if distance < self.nodes[neighbor].distance:
                    self.nodes[neighbor].distance = distance
                    self.nodes[neighbor].previous = current_node_name
                    heuristic = self.heuristic(neighbor, end)
                    priority = distance + heuristic
                    heapq.heappush(queue, (priority, neighbor))
        return self.reconstruct_path(end)

    def reconstruct_path(self, node):
        path = []
        while node:
            path.append(node.name)
            node = self.nodes[node.name].previous
        return list(reversed(path))

    def heuristic(self, node, end):
        # Manhattan distance heuristic for grid graphs
        return abs(int(node) - int(end)) + (abs(ord(node[0]) - ord(end[0])))

def main():
    graph = Graph()
    nodes = ['A', 'B', 'C', 'D', 'E']
    edges = [('A', 'B'), ('A', 'C'), ('B', 'D'), ('C', 'D'), ('D', 'E'), ('E', 'C')]
    for node_name in nodes:
        graph.add_node(Node(node_name))
    for edge in edges:
        graph.nodes[edge[0]].edges = edge[1:]
        graph.nodes[edge[1]].edges = [edge[0]]
    start = 'A'
    end = 'E'
    print("Dijkstra's Algorithm:", graph.dijkstra(start, end))
    print("A* Algorithm:", graph.a_star(start, end))

if __name__ == '__main__':
    main()