import sys
sys.setrecursionlimit(10000)

screen_size = 4
buttons = []
explored = set()
total_sum = 0

with open("input") as file:
    buttons = [i.strip("[]") for i in file.read().split()]
    file.close()

def apply_rule(current_num: int, op):
    if op[0]=='*' and (current_num * int(op[1:]))<10**screen_size:
        current_num *= int(op[1:])
    elif op[0]=='/':
        current_num //= int(op[1:])
    elif op[0]=='o' and int(oct(current_num)[2:])<10**screen_size:
        current_num = int(oct(current_num)[2:])
    elif op[0]=='b':
        current_num //= 10
    elif len(op)==1 and (current_num*10 + int(op))<10**screen_size:
        current_num = current_num*10 + int(op)
    elif len(op)==4:
        current_num = int(str(current_num).replace(op[0],op[3]))
    return current_num

def recursive_search(current_num: int):
    global total_sum
    for button in buttons:
        prev = current_num
        current_num = apply_rule(current_num,button)
        if current_num in explored:
            current_num = prev
        else:
            explored.add(current_num)
            total_sum += current_num
            recursive_search(current_num)
        current_num = prev

recursive_search(0)
print(f'The total sum of possible numbers is: {total_sum}')