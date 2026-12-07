import matplotlib.pyplot as plt
import networkx as nx
import numpy as np

nodes = set()
edges = []

for line in open(0):
    u, rest = line.split('-')
    nodes.add(u)
    rest = rest.strip()
    for v in rest.split(','):
        nodes.add(v)
        edges.append((u, v))

G = nx.Graph()
G.add_nodes_from(nodes)
G.add_edges_from(edges)

pos = nx.kamada_kawai_layout(G)

P = np.array([
        [pos['1'][0], pos['2'][0], pos['3'][0]],
        [pos['1'][1], pos['2'][1], pos['3'][1]],
        [          1,           1,           1]])

Q = np.array([
        [47, 29, 56],
        [30, 59, 35],
        [ 1,  1,  1]])

M = Q @ np.linalg.inv(P)

print(M @ np.array([[pos['2026'][0]],[pos['2026'][1]],[1]]))
