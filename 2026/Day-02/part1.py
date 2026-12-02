order = "roygbv"
distance = 0
position = 'r'

def getDistance(position, destination):
    pos_num = order.find(position)
    dest_num = order.find(destination)
    return (dest_num - pos_num) if dest_num > pos_num else (6 - (pos_num - dest_num))

with open("input") as file:
    waypoints = file.readline()
    for c in waypoints[:-1]:
        distance += getDistance(position, c)
        position = c
    file.close()

print(f'The final distance traveled by the robot is: {distance}')