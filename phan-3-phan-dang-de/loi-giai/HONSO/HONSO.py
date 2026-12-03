# HONSO - Hỗn số. Thử các hoán vị, so sánh bằng Fraction (chính xác, không tràn số).
import sys, os
from fractions import Fraction
from itertools import permutations

def main():
    if os.path.exists("HONSO.INP"):
        sys.stdin = open("HONSO.INP"); sys.stdout = open("HONSO.OUT", "w")
    v = sorted(map(int, sys.stdin.read().split()))
    best = None
    for a, b, c in permutations(v):      # thứ tự từ điển, như next_permutation
        if c == 0:
            continue
        val = Fraction(a * c + b, c)
        if best is None or val > best[0]:
            best = (val, a, b, c)
    print(-1 if best is None else f"{best[1]} {best[2]} {best[3]}")

main()
