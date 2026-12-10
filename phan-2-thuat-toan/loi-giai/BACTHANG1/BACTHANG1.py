# BACTHANG1 - code Python (Phần 2, 10-quy-hoach-dong)
import sys, os

def giai(n):
    f = [0] * (max(n, 3) + 1)
    f[2], f[3] = 1, 2
    for i in range(4, n + 1):
        f[i] = f[i - 1] + f[i - 2]
    print(f[n])

def main():
    giai(int(sys.stdin.read()))

main()
