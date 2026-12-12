instructions = []

with open("input") as file:
    for line in file.readlines():
        instruction = []
        num = ""
        # acc = acc + X
        if line[6]=='a':
            instruction.append("+")
            i = 0
            for i in range(12,len(line)):
                if line[i]==" " or line[i]=="\n":
                    break
                num += line[i]
            instruction.append(num)
            if len(line)>i+1 and line[i+1]=='i':
                instruction.append(line[i+8])
                new_num = ""
                i += 10
                for i in range(i,len(line)):
                    if line[i]=='\n':
                        break
                    new_num += line[i]
                instruction.append(new_num)
        # acc = X - acc
        else:
            instruction.append("-")
            i = 0
            for i in range(6,len(line)):
                if line[i]==" " or line[i]=="\n":
                    break
                num += line[i]
            instruction.append(num)
            if len(line)>i+7 and line[i+7]=='i':
                instruction.append(line[i+14])
                new_num = ""
                i += 16
                for i in range(i,len(line)):
                    if line[i]=='\n':
                        break
                    new_num += line[i]
                instruction.append(new_num)
        instructions.append(instruction)
    file.close()

def executeInstructions(acc):
    for instruction in instructions:
        if instruction[0]=="+":
            if len(instruction)==4:
                if instruction[2]==">" and acc > int(instruction[3]):
                    acc += int(instruction[1])
                elif instruction[2]=="<" and acc < int(instruction[3]):
                    acc += int(instruction[1])
            else:
                acc += int(instruction[1])
        elif instruction[0]=="-":
            if len(instruction)==4:
                if instruction[2]==">" and acc > int(instruction[3]):
                    acc = int(instruction[1]) - acc
                elif instruction[2]=="<" and acc < int(instruction[3]):
                    acc = int(instruction[1]) - acc
            else:
                acc = int(instruction[1]) - acc
    return acc

print(f"The location for ID 2026 is: {executeInstructions(2026)}")