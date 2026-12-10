# TH - code Python (Phần 2, 05-doan-con)
import sys

def main():
    data = sys.stdin.read().split()
    n, q = int(data[0]), int(data[1])
    a = [0] + list(map(int, data[2:2 + n]))
    f = [0] * (n + 2)
    for i in range(1, n + 1):
        f[i] = f[i - 1] + a[i]
    g = [0] * (n + 2)
    for i in range(n, 0, -1):
        g[i] = a[i] + g[i + 1]
    out = []
    pos = 2 + n
    for _ in range(q):
        c, x = data[pos], int(data[pos + 1])
        pos += 2
        out.append(f[x] if c == "T" else g[x])
    print("\n".join(map(str, out)))

main()
