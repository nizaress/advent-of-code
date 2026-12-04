barcodes = []

with open("input") as file:
    barcodes = [i.strip() for i in file.readlines()]
    file.close()

def getNumInstructions(code: str):
    if len(set(code).difference('?'))<=1:
        return 1
    for curr_size in range(2,len(code)):
        if all(len(set(code[i::curr_size]).difference('?'))<=1 for i in range(curr_size)):
            return curr_size
    return len(code)
    

total_instructions = 0
for code in barcodes:
    total_instructions += getNumInstructions(code)

print(f'The total number of required instructions is: {total_instructions}')