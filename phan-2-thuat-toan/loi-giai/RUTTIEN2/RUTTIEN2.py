# RUTTIEN2 - code Python (Phần 2, 11-vet-can-quay-lui)
import sys, os

def main():
    data = list(map(int, sys.stdin.read().split()))
    m, n = data[0], data[1]
    a = [0] + data[2:2 + n]            # a[1..n]
    d = 0

    def vet(i, s):                     # truyền s làm tham số: khỏi cần biến toàn cục và bước "trừ lại"
        nonlocal d
        for j in range((m - s) // a[i] + 1):
            s2 = s + j * a[i]
            if i == n:
                if s2 == m:
                    d += 1
            else:
                vet(i + 1, s2)

    vet(1, 0)
    print(d)

main()
