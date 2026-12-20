#!/usr/bin/env python3
import sys


target_word = "SHOVEL"
if len(sys.argv) > 1:
    target_word = sys.argv[1]


ids: dict[str, int] = {}
num_locations: int = 0

matrix: list[dict[int, float]] = []
target_x: list[float] = []
target_y: list[float] = []


def location_id(location_name: str) -> int:
    global ids
    global num_locations
    if not location_name in ids:
        ids[location_name] = num_locations
        num_locations += 1
    return ids[location_name]


for line in sys.stdin:
    line_parts = line.split()
    location1 = location_id(line_parts[0])
    if line_parts[2] == "at":
        x, y = map(int, line_parts[3].split(","))
        matrix.append({ location1: 1 })
        target_x.append(x)
        target_y.append(y)
        continue
    if line_parts[2] == "between":
        location2 = location_id(line_parts[3])
        location3 = location_id(line_parts[5])
        matrix.append({
            location1: 2,
            location2: -1,
            location3: -1
        })
        target_x.append(0)
        target_y.append(0)
    if line_parts[3] == "from":
        dx, dy = map(int, line_parts[2].split(","))
        location2 = location_id(line_parts[4])
        matrix.append({ location1: 1, location2: -1 })
        target_x.append(dx)
        target_y.append(dy)
        continue


for location in range(num_locations):
    for row in range(location + 1, len(matrix)):
        if matrix[row].get(location, 0) != 0:
            matrix[location], matrix[row] = matrix[row], matrix[location]
            target_x[location], target_x[row] = target_x[row], target_x[location]
            target_y[location], target_y[row] = target_y[row], target_y[location]
            break

    if location >= len(matrix) or matrix[location].get(location, 0) == 0:
        matrix.append({})
        target_x.append(0)
        target_y.append(0)
        matrix[location], matrix[-1] = matrix[-1], matrix[location]
        target_x[location], target_x[-1] = target_x[-1], target_x[location]
        target_y[location], target_y[-1] = target_y[-1], target_y[location]
        continue
    
    leading_entry = matrix[location][location]
    for other_location in matrix[location]:
        matrix[location][other_location] /= leading_entry

    target_x[location] /= leading_entry
    target_y[location] /= leading_entry

    for other_row in range(len(matrix)):
        if other_row == location: continue
        if not location in matrix[other_row]: continue
        if matrix[other_row][location] == 0: continue
        
        leading_entry = matrix[other_row][location]
        for other_location in matrix[location]:
            matrix[other_row][other_location] = \
                matrix[other_row].get(other_location, 0) - \
                leading_entry * matrix[location][other_location] 

        del matrix[other_row][location]

        target_x[other_row] -= leading_entry * target_x[location]
        target_y[other_row] -= leading_entry * target_y[location]


for row in range(len(matrix)):
    for location in range(num_locations):
        if location in matrix[row] and matrix[row][location] == 0:
            del matrix[row][location]

target_location = location_id(target_word)

for row, x, y in zip(matrix, target_x, target_y):
    if target_location in row:
        if row[target_location] != 0:
            print(row, x, y)
