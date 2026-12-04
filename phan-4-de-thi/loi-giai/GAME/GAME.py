# GAME - Trò chơi. f[i] = min f[j] + |h[i]-h[j]| với i-K <= j < i.  O(N*K) = 10^7:
# viết vòng trong bằng min(...) trên generator để Python chạy kịp.
import sys, os

def main():
    if os.path.exists("GAME.INP"):
        sys.stdin = open("GAME.INP"); sys.stdout = open("GAME.OUT", "w")
    data = sys.stdin.buffer.read().split()
    n, k = int(data[0]), int(data[1])
    h = list(map(int, data[2:2 + n]))
    f = [0] * n
    for i in range(1, n):
        hi = h[i]
        lo = i - k if i > k else 0
        f[i] = min(f[j] + abs(hi - h[j]) for j in range(lo, i))
    print(f[n - 1])

main()
