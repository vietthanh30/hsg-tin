# MINIMUM - code Python (Phần 2, 12-stack-queue-deque)
import sys, os
from collections import deque

def main():
    data = sys.stdin.buffer.read().split()
    n, k = int(data[0]), int(data[1])
    a = [0] + list(map(int, data[2:2 + n]))
    q = deque()
    out = []
    for i in range(1, n + 1):
        ai = a[i]
        while q and a[q[-1]] >= ai:
            q.pop()
        q.append(i)
        if i >= k:                     # từ i = k mới đủ một đoạn
            if q[0] + k <= i:
                q.popleft()
            out.append(a[q[0]])
    sys.stdout.write("\n".join(map(str, out)) + "\n")

main()
