instructions = []
infinity = 10**18

with open("input") as file:
    for line in file.readlines():
        instruction = []
        num = ""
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

def restrictIntervals(intervals, low, high):
    return [(max(start, low), min(end, high)) for start, end in intervals if max(start, low) <= min(end, high)]

def mergeIntervals(intervals):
    merged = []
    for start, end in sorted(intervals):
        if merged and start <= merged[-1][1] + 1:
            merged[-1] = (merged[-1][0], max(merged[-1][1], end))
        else:
            merged.append((start, end))
    return merged

def countLocations(item):
    intervals = [(item, item)]
    for instruction in reversed(instructions):
        value = int(instruction[1])
        run_low, run_high, skip_low, skip_high = -infinity, infinity, 1, 0
        if len(instruction)==4:
            limit = int(instruction[3])
            if instruction[2]==">":
                run_low = limit + 1
                skip_low, skip_high = -infinity, limit
            else:
                run_high = limit - 1
                skip_low, skip_high = limit, infinity

        if instruction[0]=="+":
            before_run = [(start - value, end - value) for start, end in intervals]
        else:
            before_run = [(value - end, value - start) for start, end in intervals]
        before_run = restrictIntervals(before_run, run_low, run_high)
        before_skip = restrictIntervals(intervals, skip_low, skip_high)
        intervals = mergeIntervals(before_run + before_skip)
    return sum(end - start + 1 for start, end in intervals)

print(f"The number of location IDs for item 2026 is: {countLocations(2026)}")