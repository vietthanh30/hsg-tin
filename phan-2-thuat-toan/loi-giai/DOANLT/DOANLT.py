# DOANLT - code Python (Phần 2, 05-doan-con)
import sys, os
from itertools import accumulate

def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    f = [0] + list(accumulate(map(int, data[1:1 + n])))   # f[i] = a[1] + ... + a[i]
    m = int(data[1 + n])
    q = list(map(int, data[2 + n:2 + n + 2 * m]))
    out = [f[q[2 * i + 1]] - f[q[2 * i] - 1] for i in range(m)]   # s = f[y] - f[x-1]
    sys.stdout.write("\n".join(map(str, out)) + "\n")

main()
