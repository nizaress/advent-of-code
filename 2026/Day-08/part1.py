password = ""
seed = ""
start = length = 0

with open("input") as file:
    seed = file.readline().split()[-1]
    start = int(file.readline().split()[-1])
    length = int(file.readline().split()[-1])
    file.close()

expected_len = start + length

for step in range(1,expected_len):
    seed += seed[step-1:step*2-1][::-1]
    if len(seed)>=expected_len:
        password = seed[start-1:start-1+length]
        break

print(f"The password is: {password}")