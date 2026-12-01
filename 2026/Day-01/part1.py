from collections import Counter

with open("input") as file:
    counts = Counter([int(i) for i in file.readlines()])
    file.close()

solution = 1
for id, count in counts.most_common()[0:3]:
    solution *= id
    
print(f'The final password is: {solution}')