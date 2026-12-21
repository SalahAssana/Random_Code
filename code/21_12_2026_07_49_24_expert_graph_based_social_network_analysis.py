# graph_based_social_network_analysis.py

import networkx as nx
import matplotlib.pyplot as plt
from scipy.stats import entropy
import numpy as np

class SocialNetwork:
    def __init__(self):
        self.G = nx.Graph()

    def add_nodes(self, nodes):
        for node in nodes:
            self.G.add_node(node)

    def add_edges(self, edges):
        for edge in edges:
            self.G.add_edge(*edge)

    def centrality_measures(self):
        degree_centrality = nx.degree_centrality(self.G)
        closeness_centrality = nx.closeness_centrality(self.G)
        betweenness_centrality = nx.betweenness_centrality(self.G)
        return {
            'degree': degree_centrality,
            'closeness': closeness_centrality,
            'betweenness': betweenness_centrality
        }

    def visualize_network(self):
        pos = nx.spring_layout(self.G, k=0.5, iterations=50)
        nx.draw_networkx(self.G, pos, with_labels=True, node_color='lightblue', edge_color='gray')
        plt.show()

    def analyze_influential_nodes(self, threshold):
        influential_nodes = []
        centrality_measures = self.centrality_measures()
        for node in self.G.nodes:
            degree_centrality = centrality_measures['degree'].get(node, 0)
            closeness_centrality = centrality_measures['closeness'].get(node, 0)
            betweenness_centrality = centrality_measures['betweenness'].get(node, 0)
            total_centrality = degree_centrality + closeness_centrality + betweenness_centrality
            if total_centrality > threshold:
                influential_nodes.append(node)
        return influential_nodes

if __name__ == '__main__':
    social_network = SocialNetwork()
    nodes = ['Alice', 'Bob', 'Charlie', 'David', 'Eve']
    edges = [('Alice', 'Bob'), ('Bob', 'Charlie'), ('Charlie', 'David'), ('David', 'Eve'), ('Eve', 'Alice')]
    social_network.add_nodes(nodes)
    social_network.add_edges(edges)
    influential_nodes = social_network.analyze_influential_nodes(threshold=0.5)
    print(f"Influential nodes: {influential_nodes}")
    social_network.visualize_network()