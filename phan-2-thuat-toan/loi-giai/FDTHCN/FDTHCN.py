# FDTHCN - code Python (Phần 2, 01-ky-thuat-can-luu-y)
import sys, os

def main():
    if os.path.exists("dthcn.inp"):          # có file thì đọc/ghi file, không thì bàn phím
        sys.stdin = open("dthcn.inp", "r")
        sys.stdout = open("dthcn.out", "w")
    cd, cr = map(int, sys.stdin.read().split())
    print(cd * cr)

main()
