# GIFT - Đố vui tin học. Dãy con có a[j] >= a[i] + K, dài nhất.
# f[i] = 1 + max f[j] với a[j] <= a[i] - K; Fenwick lưu max f theo giá trị: O(N log V).
# (QHĐ O(N^2) = 10^8 phép trong Python sẽ quá thời gian.)
import sys, os

def main():
    if os.path.exists("GIFT.INP"):
        sys.stdin = open("GIFT.INP"); sys.stdout = open("GIFT.OUT", "w")
    data = sys.stdin.buffer.read().split()
    n, k = int(data[0]), int(data[1])
    a = list(map(int, data[2:2 + n]))
    V = max(a)
    bit = [0] * (V + 1)
    best = 0
    for x in a:
        q = x - k; f = 0
        while q > 0:
            if bit[q] > f: f = bit[q]
            q -= q & -q
        f += 1
        p = x
        while p <= V:
            if bit[p] < f: bit[p] = f
            p += p & -p
        if f > best: best = f
    print(best)

main()
