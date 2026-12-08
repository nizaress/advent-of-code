import math

adjacencies = {}
map = []

with open("input") as file:
    for line in file:
        node, adj_nodes = line.strip().split("-")
        node = int(node)
        if node not in adjacencies:
            adjacencies[node] = []
        for id in adj_nodes.split(","):
            id = int(id)
            adjacencies[node].append(id)
            if id not in adjacencies:
                adjacencies[id] = []
            adjacencies[id].append(node)
L = int(math.sqrt(len(adjacencies)))

for i in range(L):
    row = []
    for j in range(L):
        row.append(0)
    map.append(row)

explored = set()
corner_id = 0
for node, adj in adjacencies.items():
    if len(adj) == 2:
        corner_id = node
        break
map[0][0] = corner_id
explored.add(corner_id)

for i in range(L-1):
    for j in range(L):
        for id in adjacencies[map[i][j]]:
            if id in explored:
                continue
            explored.add(id)

            if i == 0 and j == 0 and map[0][1] == 0:
                map[0][1] = id
            elif i == 0 and j == 0:
                map[1][0] = id
            else:
                neighbors = adjacencies[id]
                if j > 0:
                    if map[i+1][j-1] in neighbors:
                        map[i+1][j] = id
                    else:
                        map[i][j+1] = id
                elif j == 0:
                    map[i+1][j] = id

print(f"This is the ID of the light in the middle: {map[L//2][L//2]}")