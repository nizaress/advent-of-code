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
            explored_points = set()
            
            while k<M:
                while l<N:
                    if map[k][l]=='#':
                        vert_disp = k-i; horiz_disp = l-j
                        
                        # Up left corner
                        if horiz_disp<0 and j+vert_disp<N and k-horiz_disp<M and (k,l) not in explored_points:
                            if map[i-horiz_disp][j+vert_disp]=='#' and map[k-horiz_disp][l+vert_disp]=='#':
                                explored_points.add((k,l))
                                explored_points.add((i-horiz_disp, j+vert_disp))
                                squares += 1
                                l += 1
                                continue
                        
                        #Up right corner
                        if horiz_disp>0 and j-vert_disp>=0 and k+horiz_disp<M and (k,l) not in explored_points:
                            if map[i+horiz_disp][j-vert_disp]=='#' and map[k+horiz_disp][l-vert_disp]=='#':
                                explored_points.add((k,l))
                                explored_points.add((i+horiz_disp, j-vert_disp))
                                squares += 1
                                l += 1
                                continue
                        
                    l += 1
                k += 1
                l = 0

print(f'The number of squares in the map is: {squares}')