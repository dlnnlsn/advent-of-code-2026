#!/usr/bin/env python3

from collections import Counter


id_counter = Counter()

try:
    while True:
        id = int(input())
        id_counter[id] += 1
except EOFError:
    pass


product = 1

for id, count in id_counter.most_common()[-1:-4:-1]:
    product *= id

print(product)
