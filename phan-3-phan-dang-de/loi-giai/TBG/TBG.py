# TBG - Tải bài giảng. T0 = ceil(Z*(X - Y) / Y): điều kiện chặt nhất ở giây cuối cùng.
import sys, os

def main():
    if os.path.exists("TBG.INP"):
        sys.stdin = open("TBG.INP"); sys.stdout = open("TBG.OUT", "w")
    x, y, z = map(int, sys.stdin.read().split())
    print(-(-z * (x - y) // y))          # -(-a // b) = làm tròn lên

main()
