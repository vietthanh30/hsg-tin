# MAXPRO1 - Tích lớn nhất. Python: số nguyên không tràn, % luôn cho số dư không âm (khi M > 0).
import sys, os

def main():
    if os.path.exists("MAXPRO1.INP"):
        sys.stdin = open("MAXPRO1.INP"); sys.stdout = open("MAXPRO1.OUT", "w")
    a, b, c, m = map(int, sys.stdin.read().split())
    print(max(a * b, a * c, b * c) % m)

main()
