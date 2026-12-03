map = []
squares = 0

with open("input") as file:
    for line in file.readlines():
        map.append(line)
    file.close()

M = len(map)
N = len(map[0])
for i in range(M):
    for j in range(N):
        if map[i][j]=='#':
            k = i; l = j+1
            while l<N:
                if map[k][l]=='#' and (k+(l-j))<M and map[k+(l-j)][l]=='#' and map[k+(l-j)][j]=='#':
                    squares += 1
                l += 1

print(f'The number of squares in the map is: {squares}')