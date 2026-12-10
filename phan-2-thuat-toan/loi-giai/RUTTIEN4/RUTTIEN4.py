# RUTTIEN4 - code Python (Phần 2, 11-vet-can-quay-lui)
import sys, os

def main():
    data = list(map(int, sys.stdin.read().split()))
    n, m = data[0], data[1]
    a = [0] + data[2:2 + n]
    con = [True] * (n + 1)             # con[j] = True: tờ j chưa bị rút
    d = 0

    def vet(s):
        nonlocal d
        for j in range(1, n + 1):
            if con[j]:
                con[j] = False
                s2 = s + a[j]
                if s2 >= m:
                    if s2 == m:
                        d += 1
                else:
                    vet(s2)
                con[j] = True          # trả tờ j lại để thử khả năng khác

    vet(0)
    print(d)

main()
