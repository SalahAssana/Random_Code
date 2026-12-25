import random
import threading
from collections import defaultdict

class Node:
    def __init__(self, id):
        self.id = id
        self.data = {}
        self.lock = threading.Lock()

    def get(self, key):
        with self.lock:
            if key in self.data:
                return self.data[key]
            else:
                return None

    def put(self, key, value):
        with self.lock:
            self.data[key] = value

class DistributedSystem:
    def __init__(self, num_nodes):
        self.nodes = [Node(i) for i in range(num_nodes)]
        self.config = defaultdict(int)

    def get(self, key):
        node_id = random.randint(0, len(self.nodes) - 1)
        return self.nodes[node_id].get(key)

    def put(self, key, value):
        node_id = random.randint(0, len(self.nodes) - 1)
        self.nodes[node_id].put(key, value)

    def get_config(self):
        return dict(self.config)

def worker(node, system):
    while True:
        key = f"key_{random.randint(10000, 99999)}"
        value = random.randint(0, 1000)
        system.put(key, value)
        print(f"Node {node.id} put {key} with value {value}")

if __name__ == '__main__':
    num_nodes = 5
    system = DistributedSystem(num_nodes)

    threads = [threading.Thread(target=worker, args=(node, system)) for node in system.nodes]
    for t in threads:
        t.start()

    while True:
        pass