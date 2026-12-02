from collections import Counter

order = "roygbv"
distance = 0
position = 'r'

def getDistance(position, destination):
    pos_num = order.find(position)
    dest_num = order.find(destination)
    return (dest_num - pos_num) if dest_num > pos_num else (6 - (pos_num - dest_num))

def getNextDestination(count):
    global position
    for dest in order[order.find(position)::-1] + order[-1:order.find(position):-1]:
        if count[dest] > 0:
            count[dest] -= 1
            prov = position
            position = dest
            return getDistance(prov,dest)
    return 0

with open("input") as file:
    waypoints = file.readline()
    length = len(waypoints) - 1
    count = Counter(waypoints[:-1])
    
    for i in range(length):
        distance += getNextDestination(count)
    
    file.close()

print(f'The final distance traveled by the robot is: {distance}')