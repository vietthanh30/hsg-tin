# PNUMBER - code Python (Phần 2, 07-so-hoc)
import sys, os

def sang(maxx):
    p = bytearray(maxx + 1)
    p[0] = p[1] = 1
    i = 2
    while i * i <= maxx:
        if p[i] == 0:
            # gán cả dãy bội i*i, i*i+i, ... trong MỘT lệnh: nhanh gấp nhiều lần vòng for
            p[i * i::i] = b"\x01" * len(range(i * i, maxx + 1, i))
        i += 1
    return p

def main():
    a, b = map(int, sys.stdin.read().split())
    p = sang(b)
    print("\n".join(str(i) for i in range(a, b + 1) if p[i] == 0))

main()
