# TSNT - code Python (Phần 2, 07-so-hoc)
import sys, os

def pt_tsnt(n):
    res = []
    while n % 2 == 0:            # tách riêng thừa số 2, sau đó chỉ thử số lẻ: nhanh gấp đôi
        res.append(2)
        n //= 2
    i = 3
    while i * i <= n:
        while n % i == 0:
            res.append(i)
            n //= i
        i += 2
    if n > 1:
        res.append(n)
    return res

def main():
    print(*pt_tsnt(int(sys.stdin.read())))

main()
