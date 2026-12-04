with open("input") as file:
    barcode = ''.join(i.strip() for i in file.readlines())
    file.close()

instructions = 0

if len(set(barcode).difference('?'))<=1:
    instructions = 1
else:
    for curr_size in range(2,len(barcode)):
        if all(len(set(barcode[i::curr_size]).difference('?'))<=1 for i in range(curr_size)):
            instructions = curr_size
            break
    if instructions==0:
        instructions = len(barcode)

print(f'The total number of required instructions is: {instructions}')
