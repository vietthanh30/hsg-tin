# MLT - code Python (Phần 2, 13-loang)
import sys, os
from collections import deque

def main():
    data = sys.stdin.read().split()
    n, m = int(data[0]), int(data[1])
    # viền -1 bao quanh bảng: khỏi phải kiểm tra ô ra ngoài bảng
    a = [[-1] * (m + 2)]
    for i in range(n):
        a.append([-1] + [int(x) for x in data[2 + i * m:2 + (i + 1) * m]] + [-1])
    a.append([-1] * (m + 2))

    HUONG = ((-1, 0), (0, 1), (1, 0), (0, -1))

    def loang(x, y):                   # BFS từ ô (x, y), trả về diện tích miền
        s = 0
        q = deque([(x, y)])
        a[x][y] = 2                    # đánh dấu đã loang
        while q:
            xx, yy = q.popleft()
            s += 1
            for dx, dy in HUONG:
                u, v = xx + dx, yy + dy
                if a[u][v] == 0:
                    a[u][v] = 2
                    q.append((u, v))
        return s

    d = smax = xmax = ymax = 0
    for i in range(1, n + 1):
        for j in range(1, m + 1):
            if a[i][j] == 0:
                d += 1
                s = loang(i, j)
                if s > smax:           # dấu > : giữ miền gặp trước khi bằng nhau
                    smax, xmax, ymax = s, i, j
    print(d)
    print(smax)
    print(xmax, ymax)

main()
