from collections import deque

map_regions = []

with open("input") as file:
    map = []
    for line in file.readlines():
        if line is not None and line!="" and line!="\n":
            map.append(line)
        else:
            map_regions.append(map)
            map = []
    if map!=[]:
        map_regions.append(map)
    file.close()

directions = [(-1, 0), (1, 0), (0, -1), (0, 1)]
unreachable = 10**9


def computeDistances(region, start):
    distances = {start: 0}
    pending = deque([start])
    while pending:
        i, j = pending.popleft()
        for di, dj in directions:
            ni, nj = i + di, j + dj
            if not (0 <= ni < len(region) and 0 <= nj < len(region[0])):
                continue
            if region[ni][nj] == "#" or (ni, nj) in distances:
                continue
            distances[(ni, nj)] = distances[(i, j)] + 1
            pending.append((ni, nj))
    return distances


def computeMinInstructions(region):
    region = [line.strip() for line in region]
    robots = [(i, j) for i, row in enumerate(region) for j, c in enumerate(row) if c == "@"]
    shelters = [(i, j) for i, row in enumerate(region) for j, c in enumerate(row) if c == "S"]
    if len(robots) > len(shelters):
        raise ValueError("There are more robots than shelters.")

    cost = []
    for robot in robots:
        distances = computeDistances(region, robot)
        cost.append([distances.get(shelter, unreachable) for shelter in shelters])

    best = [unreachable] * (1 << len(robots))
    best[0] = 0
    for s in range(len(shelters)):
        for mask in range(len(best) - 1, -1, -1):
            for r in range(len(robots)):
                if (mask >> r) & 1:
                    continue
                best[mask | (1 << r)] = min(best[mask | (1 << r)], best[mask] + cost[r][s])
    return best[-1]


result = 1
for region in map_regions:
    result *= computeMinInstructions(region)
print(f"The result is: {result}")