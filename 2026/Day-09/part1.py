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


def possible_traces(i, j):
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


def repair_circuit():
    changed = True
    while changed:
        changed = False
        for i in range(N):
            for j in range(M):
                if grid[i][j] != ".":
                    continue
                possible = possible_traces(i, j)
                if len(possible) == 1:
                    grid[i][j] = possible[0]
                    changed = True


def computePrintingTime():
    repair_circuit()
    time = 0
    for i in range(N):
        for j in range(M):
            if grid[i][j] != ".":
                time += trace_microseconds[grid[i][j]] * (i+1+1000*j)
    return time


print("The printing time of the repaired board is:", computePrintingTime(), "microseconds")