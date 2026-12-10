# BHTHOI - code Python (Phần 2, 06-bang-con)
import sys
from itertools import accumulate

def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    pos = 1
    N2 = 2 * n
    b = [[0] * (N2 + 1) for _ in range(N2 + 1)]
    for i in range(1, n + 1):
        for j in range(1, n + 1):
            b[i - j + n][i + j] = int(data[pos]); pos += 1      # xoay 45°: (i, j) -> (u, v)
    f = [[0] * (N2 + 1)]
    for u in range(1, N2 + 1):
        f.append([x + y for x, y in zip(f[u - 1], accumulate(b[u]))])

    m = int(data[pos]); pos += 1
    out = []
    for _ in range(m):
        x, y, k = int(data[pos]), int(data[pos + 1]), int(data[pos + 2]); pos += 3
        u, v = x - y + n, x + y
        u1, v1, u2, v2 = u - k, v - k, u + k, v + k
        out.append(f[u2][v2] - f[u1 - 1][v2] - f[u2][v1 - 1] + f[u1 - 1][v1 - 1])
    sys.stdout.write("\n".join(map(str, out)) + "\n")

main()
