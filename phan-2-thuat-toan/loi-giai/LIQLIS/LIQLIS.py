# LIQLIS - code Python (Phần 2, 10-quy-hoach-dong)
import sys, os
from bisect import bisect_left

def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = [0] + list(map(int, data[1:1 + n]))
    t = [0] * (n + 1)
    gt, cs = [], []
    for i in range(1, n + 1):
        x = a[i]
        k = bisect_left(gt, x)
        t[i] = cs[k - 1] if k > 0 else 0
        if k == len(gt):
            gt.append(x); cs.append(i)
        else:
            gt[k] = x; cs[k] = i
    print(len(gt))
    ds = []
    k = cs[-1]
    while k > 0:
        ds.append(k)
        k = t[k]
    print(*reversed(ds))

main()
