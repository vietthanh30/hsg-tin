# POWER - code Python (Phần 2, 11-vet-can-quay-lui)
import sys, os
M = 1000000009

def lt(a, n):                          # đệ quy chỉ sâu log2(n) <= 60 tầng: an toàn
    if n == 0:
        return 1
    t = lt(a, n // 2)
    t = t * t % M
    if n % 2 == 0:
        return t
    return t * (a % M) % M

def main():
    data = list(map(int, sys.stdin.read().split()))
    t = data[0]
    out = []
    for i in range(t):
        a, n = data[1 + 2 * i], data[2 + 2 * i]
        out.append(lt(a, n))           # Python có sẵn: pow(a, n, M) cho cùng kết quả
    print("\n".join(map(str, out)))

main()
