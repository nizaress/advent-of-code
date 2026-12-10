grid = []

with open("input") as file:
    grid = file.readlines()
    file.close()

grid = [list(line.strip()) for line in grid if line.strip()]

blocks = {"up": "#-LJ", "down": "#-F7", "left": "#|7J", "right": "#|FL"}
connects = {"up": "|LJ", "down": "|F7", "left": "-7J", "right": "-FL"}
opposite = {"up": "down", "down": "up", "left": "right", "right": "left"}
delta = {"up": (-1, 0), "down": (1, 0), "left": (0, -1), "right": (0, 1)}
shapes = "|-F7LJ"
trace_microseconds = {"#": 0, "|": 2, "-": 3, "F": 5, "7": 7, "L": 11, "J": 13}

N, M = len(grid), len(grid[0])


def possible_traces(grid, i, j):
    possible = []
    for shape in shapes:
        valid = True
        for d, (di, dj) in delta.items():
            ni, nj = i + di, j + dj
            connected = shape in connects[d]
            if not (0 <= ni < N and 0 <= nj < M):
                if connected:
                    valid = False
                continue
            neighbor = grid[ni][nj]
            if connected and neighbor in blocks[d]:
                valid = False
            if not connected and neighbor in connects[opposite[d]]:
                valid = False
        if valid:
            possible.append(shape)
    return possible


def repair_circuit(grid):
    changed = True
    while changed:
        changed = False
        for i in range(N):
            for j in range(M):
                if grid[i][j] != ".":
                    continue
                possible = possible_traces(grid, i, j)
                if not possible:
                    return False
                if len(possible) == 1:
                    grid[i][j] = possible[0]
                    changed = True
    return True


def has_broken_loop(grid):
    total = sum(c != "#" for row in grid for c in row)
    visited = set()
    for i in range(N):
        for j in range(M):
            if grid[i][j] in "#." or (i, j) in visited:
                continue
            ci, cj = i, j
            came_from = None
            length = 0
            closed = False
            while True:
                visited.add((ci, cj))
                length += 1
                out = next(d for d in delta if d != came_from and grid[ci][cj] in connects[d])
                ni, nj = ci + delta[out][0], cj + delta[out][1]
                if (ni, nj) == (i, j):
                    closed = True
                    break
                if grid[ni][nj] in "#.":
                    break
                ci, cj = ni, nj
                came_from = opposite[out]
            if closed and length != total:
                return True
    return False


def solve_circuit(grid):
    if not repair_circuit(grid) or has_broken_loop(grid):
        return None
    best = None
    for i in range(N):
        for j in range(M):
            if grid[i][j] == ".":
                possible = possible_traces(grid, i, j)
                if best is None or len(possible) < len(best[2]):
                    best = (i, j, possible)
    if best is None:
        return grid
    i, j, possible = best
    for shape in possible:
        attempt = [row[:] for row in grid]
        attempt[i][j] = shape
        solution = solve_circuit(attempt)
        if solution is not None:
            return solution
    return None


def computePrintingTime():
    solution = solve_circuit(grid)
    if solution is None:
        raise RuntimeError("The circuit can't be completed.")
    time = 0
    for i in range(N):
        for j in range(M):
            time += trace_microseconds[solution[i][j]] * (i+1+1000*j)
    return time


print("The printing time of the completed board is:", computePrintingTime(), "microseconds")