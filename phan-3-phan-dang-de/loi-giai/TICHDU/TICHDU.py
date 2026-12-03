# TICHDU - Tích lấy dư. Lấy dư mỗi bước để số không phình to.
import sys, os

def main():
    if os.path.exists("TICHDU.INP"):
        sys.stdin = open("TICHDU.INP"); sys.stdout = open("TICHDU.OUT", "w")
    a, b, c = map(int, sys.stdin.read().split())
    r = 1 % c
    for i in range(a, b + 1):
        r = r * i % c
    print(r)

main()
