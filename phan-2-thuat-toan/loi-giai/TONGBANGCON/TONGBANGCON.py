# TONGBANGCON - code Python (Phần 2, 06-bang-con)
import sys
from itertools import accumulate

def main():
    data = sys.stdin.buffer.read().split()
    pos = 0
    m, n = int(data[0]), int(data[1]); pos = 2
    # f[i][j] = tổng bảng con (1,1)-(i,j); hàng 0 và cột 0 bằng 0
    f = [[0] * (n + 1)]
    for i in range(1, m + 1):
        row = accumulate(map(int, data[pos:pos + n])); pos += n     # tiền tố của hàng i
        # f[i][j] = f[i-1][j] + (a[i][1] + ... + a[i][j])
        f.append([0] + [x + y for x, y in zip(f[i - 1][1:], row)])
    k = int(data[pos]); pos += 1
    out = []
    for _ in range(k):
        x1, y1, x2, y2 = map(int, data[pos:pos + 4]); pos += 4
        out.append(f[x2][y2] - f[x1 - 1][y2] - f[x2][y1 - 1] + f[x1 - 1][y1 - 1])
    sys.stdout.write("\n".join(map(str, out)) + "\n")

main()
