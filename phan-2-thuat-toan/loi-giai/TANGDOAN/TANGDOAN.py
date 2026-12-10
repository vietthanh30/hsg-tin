# TANGDOAN - code Python (Phần 2, 05-doan-con)
import sys, os

def main():
    data = sys.stdin.buffer.read().split()
    pos = 0
    n = int(data[pos]); pos += 1
    a = [0] + list(map(int, data[pos:pos + n])); pos += n
    b = [0] * (n + 2)
    p = int(data[pos]); pos += 1
    for _ in range(p):
        x, y = int(data[pos]), int(data[pos + 1]); pos += 2
        b[x] += 1
        b[y + 1] -= 1
    for i in range(1, n + 1):
        b[i] += b[i - 1]
    f = [0] * (n + 1)
    for i in range(1, n + 1):
        f[i] = f[i - 1] + a[i] + b[i]        # cập nhật a[i] và tính tiền tố cùng lúc
    q = int(data[pos]); pos += 1
    out = []
    for _ in range(q):
        x, y = int(data[pos]), int(data[pos + 1]); pos += 2
        out.append(f[y] - f[x - 1])
    sys.stdout.write("\n".join(map(str, out)) + "\n")

main()
