# CHUSO0 - code Python (Phần 2, 07-so-hoc)
import sys, os

def dem(x):                     # số thừa số 5 của x
    d = 0
    while x % 5 == 0:
        x //= 5
        d += 1
    return d

def main():
    n = int(sys.stdin.read())
    res = 0
    for i in range(1, n + 1):
        res += dem(i)
    print(res)

main()
