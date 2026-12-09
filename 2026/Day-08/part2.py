import math

password = ""
seed = ""
start = length = 0

with open("input") as file:
    seed = file.readline().split()[-1]
    start = int(file.readline().split()[-1])
    length = int(file.readline().split()[-1])
    file.close()

start += 100000000000000
expected_len = start + length

def letterAt(seed, pos):
    size = len(seed)
    while pos>size:
        offset = pos-size
        step = int(math.sqrt(offset))
        
        # source for these formulas: Google Search AI, they work tho
        while step*(step+1)/2 < offset:
            step += 1
        while step>1 and (step-1)*step/2 >= offset:
            step -= 1
        
        disp = offset - (step-1)*step/2
        pos = 2*step - disp
    return seed[int(pos-1)]

for i in range(length):
    password += letterAt(seed,start+i)

print(f"The password is: {password}")