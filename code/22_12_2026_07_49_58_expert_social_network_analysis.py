import networkx as nx
import matplotlib.pyplot as plt
import numpy as np
from sklearn.cluster import KMeans
from sklearn.preprocessing import StandardScaler
from sklearn.metrics import silhouette_score

def community_detection(G, num_communities):
    # Convert to weighted graph for k-means clustering
    W = nx.to_numpy_array(G)
    W = StandardScaler().fit_transform(W)

    # Perform k-means clustering
    km = KMeans(n_clusters=num_communities)
    labels = km.fit_predict(W)

    return labels

def visualize_community(G, labels):
    pos = nx.spring_layout(G)
    node_colors = ['r' if label == 0 else 'b' for label in labels]
    plt.figure(figsize=(10,8))
    nx.draw_networkx(G, pos, node_color=node_colors, with_labels=False)
    plt.title('Community Detection')
    plt.show()

def main():
    # Synthetic data
    np.random.seed(42)
    num_nodes = 100
    G = nx.fast_gnp_random_graph(num_nodes, 0.3, seed=1234)

    # Set number of communities
    num_communities = 5

    # Run community detection algorithm
    labels = community_detection(G, num_communities)

    # Visualize the results
    visualize_community(G, labels)

if __name__ == '__main__':
    main()