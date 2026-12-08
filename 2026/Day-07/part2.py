import sys
import math

instructions = {}

with open("input") as file:
    for line in [i.strip() for i in file.readlines()]:
        parts = line.split()
        if parts[0] not in instructions:
            instructions[parts[0]] = []
        instructions[parts[0]].append(parts[2])
        # is at ...
        if parts[2]=="at":
            for i in [int(i) for i in parts[3].split(",")]:
                instructions[parts[0]].append(i)
        # is between ... and ...
        elif parts[2]=="between":
            instructions[parts[0]].append(parts[3])
            instructions[parts[0]].append(parts[5])
        # is ... from ...
        else:
            for i in [int(i) for i in parts[2].split(",")]:
                instructions[parts[0]].append(i)
            instructions[parts[0]].append(parts[4])
    file.close()


def subtract(target, source, factor):
    for var, coef in source["terms"].items():
        target["terms"][var] = target["terms"].get(var, 0) - factor*coef
        if target["terms"][var]==0:
            del target["terms"][var]
    target["x"] -= factor*source["x"]
    target["y"] -= factor*source["y"]


def add_equation(eq, solved):
    for var in list(eq["terms"]):
        if var in solved:
            subtract(eq, solved[var], eq["terms"].get(var, 0))
    if not eq["terms"]:
        return

    pivot = max(eq["terms"], key=lambda var: abs(eq["terms"][var]))
    best = eq["terms"][pivot]
    for var in eq["terms"]:
        eq["terms"][var] /= best
    eq["x"] /= best
    eq["y"] /= best
    for other in solved.values():
        if pivot in other["terms"]:
            subtract(other, eq, other["terms"][pivot])
    solved[pivot] = eq


def lround(value):
    return int(math.copysign(math.floor(abs(value)+0.5), value))


def get_coordinates(node, instructions):
    solved = {}
    for name, rule in instructions.items():
        i = 0
        while i<len(rule):
            eq = {"terms": {name: 1},"x":0, "y":0}
            if rule[i]=="at":
                eq["x"] = rule[i+1]
                eq["y"] = rule[i+2]
                i += 3
            elif rule[i]=="between":
                for other in (rule[i+1], rule[i+2]):
                    eq["terms"][other] = eq["terms"].get(other,0)-0.5
                i += 3
            else:
                eq["x"] = rule[i+1]
                eq["y"] = rule[i+2]
                eq["terms"][rule[i+3]] = eq["terms"].get(rule[i+3],0)-1
                i += 4
            eq["terms"] = {var: coef for var, coef in eq["terms"].items() if coef!=0}
            add_equation(eq, solved)

    if node not in solved or len(solved[node]["terms"])!=1:
        return sys.maxsize, sys.maxsize
    return lround(solved[node]["x"]), lround(solved[node]["y"])


barrel_coords = get_coordinates("X", instructions)
print(f"The coordinates of the barrel of quantum uncertainty are: {barrel_coords[0]},{barrel_coords[1]}")