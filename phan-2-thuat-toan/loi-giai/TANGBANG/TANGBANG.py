# TANGBANG - code Python (Phần 2, 06-bang-con)
import sys
from itertools import accumulate

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    m, n, q = data[0], data[1], data[2]
    c = [[0] * (n + 2) for _ in range(m + 2)]
    for t in range(q):
        a1, b1, a2, b2 = data[3 + 4 * t:7 + 4 * t]
        c[a1][b1] += 1
        c[a1][b2 + 1] -= 1
        c[a2 + 1][b1] -= 1
        c[a2 + 1][b2 + 1] += 1
    maxx = 0
    prev = [0] * (n + 2)
    for i in range(1, m + 1):
        # tiền tố 2 chiều: cur[j] = prev[j] + (c[i][1] + ... + c[i][j])
        cur = [x + y for x, y in zip(prev, accumulate(c[i]))]
        maxx = max(maxx, max(cur[1:n + 1]))
        prev = cur
    print(maxx)

main()
