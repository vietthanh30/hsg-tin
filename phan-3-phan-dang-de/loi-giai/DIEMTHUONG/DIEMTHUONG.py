# DIEMTHUONG - Điểm thưởng. accumulate(a, max) = dãy max tiền tố.
import sys, os
from itertools import accumulate

def main():
    if os.path.exists("DIEMTHUONG.INP"):
        sys.stdin = open("DIEMTHUONG.INP"); sys.stdout = open("DIEMTHUONG.OUT", "w")
    d = sys.stdin.read().split()
    n = int(d[0])
    print(*accumulate(map(int, d[1:1 + n]), max))

main()
