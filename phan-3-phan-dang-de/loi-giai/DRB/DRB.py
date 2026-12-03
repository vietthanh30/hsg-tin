# DRB - Đua robot. Robot đi sau chỉ đuổi kịp khi chạy nhanh hơn.
import sys, os

def main():
    if os.path.exists("DRB.INP"):
        sys.stdin = open("DRB.INP"); sys.stdout = open("DRB.OUT", "w")
    s1, v1, s2, v2 = map(int, sys.stdin.read().split())
    if s1 < s2 and v1 > v2:
        print((s2 - s1) // (v1 - v2))
    elif s2 < s1 and v2 > v1:
        print((s1 - s2) // (v2 - v1))
    else:
        print(-1)

main()
