from collections import Counter

buttons = []
explored = Counter()
total_sum = 0

with open("input") as file:
    buttons = [i.strip("[]") for i in file.read().split()]
    file.close()

def apply_rule(current_num: int, op):
    if op[0]=='*':
        current_num *= int(op[1:])
    elif op[0]=='/':
        current_num //= int(op[1:])
    elif op[0]=='o':
        current_num = int(oct(current_num)[2:])
    elif op[0]=='b':
        current_num //= 10
    elif len(op)==1:
        current_num = current_num*10 + int(op)
    else:
        current_num = int(str(current_num).replace(op[0],op[3]))
    return current_num
    
for button1 in buttons:
    current_num = apply_rule(0,button1)
    if explored[current_num]==0:
        explored[current_num] = 1
        total_sum += current_num
    elif explored[current_num]==1:
        continue
    elif explored[current_num]>1:
        explored[current_num] = 1
    
    for button2 in buttons:
        prev2 = current_num
        current_num = apply_rule(current_num,button2)
        if explored[current_num]==0:
            explored[current_num] = 2
            total_sum += current_num
        elif explored[current_num]<=2:
            current_num = prev2
            continue
        elif explored[current_num]>2:
            explored[current_num] = 2
        
        for button3 in buttons:
            prev3 = current_num
            current_num = apply_rule(current_num,button3)
            if explored[current_num]==0:
                explored[current_num] = 3
                total_sum += current_num
            current_num = prev3          
        current_num = prev2

print(f'The total sum of possible numbers is: {total_sum}')