# PUZZLE - Ghép hình. Hai kiểu ghép: ba hình một hàng, hoặc một hình + hai hình chồng nhau.
# Python: isqrt cho căn nguyên chính xác, không lo tràn số.
import sys, os
from math import isqrt
from itertools import permutations

def main():
    if os.path.exists("PUZZLE.INP"):
        sys.stdin = open("PUZZLE.INP"); sys.stdout = open("PUZZLE.OUT", "w")
    d = list(map(int, sys.stdin.read().split()))
    R = [(d[0], d[1]), (d[2], d[3]), (d[4], d[5])]
    best = -1
    for p in permutations(range(3)):
        for m in range(8):
            r = [R[p[k]][::-1] if (m >> k) & 1 else R[p[k]] for k in range(3)]
            (w1, h1), (w2, h2), (w3, h3) = r
            if h1 == h2 == h3:
                best = max(best, isqrt((w1 + w2 + w3) ** 2 + h1 ** 2))
            if w2 == w3 and h2 + h3 == h1:
                best = max(best, isqrt((w1 + w2) ** 2 + h1 ** 2))
    print(best)

main()
