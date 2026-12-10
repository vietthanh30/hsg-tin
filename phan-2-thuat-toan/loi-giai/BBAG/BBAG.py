# BBAG - code Python (Phần 2, 10-quy-hoach-dong)
import sys, os
from array import array

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    n, m = data[0], data[1]
    w = [0] + data[2:2 + 2 * n:2]
    v = [0] + data[3:3 + 2 * n:2]

    f = [array("i", [0]) * (m + 1)]          # f[0][j] = 0; mỗi hàng là array 4 byte/phần tử
    for i in range(1, n + 1):
        prev, wi, vi = f[i - 1], w[i], v[i]
        # j < w[i]: không lấy được vật i; j >= w[i]: max(không lấy, lấy)
        # zip(prev[wi:], prev) ghép từng cặp (f[i-1][j], f[i-1][j - w[i]])
        moi = list(prev[:wi]) + [x if x >= y + vi else y + vi for x, y in zip(prev[wi:], prev)]
        f.append(array("i", moi))
    print(f[n][m])

    res = []                                   # truy vết
    i, j = n, m
    while i > 0 and f[i][j] > 0:
        if f[i - 1][j] != f[i][j]:             # có lấy vật i
            res.append(i)
            j -= w[i]
        i -= 1
    print(len(res))
    print(*sorted(res))

main()
