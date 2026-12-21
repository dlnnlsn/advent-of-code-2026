#!/usr/bin/env python3

# I'm too lazy to do this properly, so we're going to go ahead and cheat

import sys

acc = 2026

for instruction in sys.stdin:
    if "if" in instruction:
        exec(instruction.strip() + " else acc")
    else:
        exec(instruction)

print(acc)

