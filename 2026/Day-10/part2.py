import heapq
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


def moveRobots(region, robots, direction):
    di, dj = direction
    targets = [(i + di, j + dj) for i, j in robots]
    stuck = [not (0 <= i < len(region) and 0 <= j < len(region[0])) or region[i][j] == "#" for i, j in targets]
    changed = True
    while changed:
        changed = False
        for r in range(len(robots)):
            if not stuck[r] and any(stuck[o] and robots[o] == targets[r] for o in range(len(robots))):
                stuck[r] = True
                changed = True
    moved = [robots[r] if stuck[r] else targets[r] for r in range(len(robots))]
    return tuple(sorted(moved))


def estimateRemaining(shelter_distances, robots):
    estimate = [unreachable] * (1 << len(robots))
    estimate[0] = 0
    for distances in shelter_distances:
        for used in range(len(estimate) - 1, -1, -1):
            for r in range(len(robots)):
                if (used >> r) & 1:
                    continue
                worst = max(estimate[used], distances.get(robots[r], unreachable))
                estimate[used | (1 << r)] = min(estimate[used | (1 << r)], worst)
    return estimate[-1]


def computeMinInstructions(region):
    region = [line.strip() for line in region]
    start = tuple(sorted((i, j) for i, row in enumerate(region) for j, c in enumerate(row) if c == "@"))
    shelters = [(i, j) for i, row in enumerate(region) for j, c in enumerate(row) if c == "S"]
    if len(start) > len(shelters):
        raise ValueError("There are more robots than shelters.")
    shelter_distances = [computeDistances(region, shelter) for shelter in shelters]

    pending = [(estimateRemaining(shelter_distances, start), 0, start)]
    fewest_instructions = {start: 0}
    while pending:
        total_estimate, instructions, robots = heapq.heappop(pending)
        if fewest_instructions[robots] < instructions:
            continue
        if total_estimate == instructions:
            return instructions
        for direction in directions:
            moved = moveRobots(region, robots, direction)
            if fewest_instructions.get(moved, unreachable) <= instructions + 1:
                continue
            fewest_instructions[moved] = instructions + 1
            heapq.heappush(pending, (instructions + 1 + estimateRemaining(shelter_distances, moved), instructions + 1, moved))
    raise ValueError("A region has no valid solution.")


result = 1
for region in map_regions:
    result *= computeMinInstructions(region)
print(f"The result is: {result}")