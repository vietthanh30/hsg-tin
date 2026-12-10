# RUTTIEN1 - code Python (Phần 2, 11-vet-can-quay-lui)
import sys, os

def main():
    m, a, b, c, d = map(int, sys.stdin.read().split())
    out = []
    for x1 in range(m // a + 1):
        for x2 in range((m - x1 * a) // b + 1):
            for x3 in range((m - x1 * a - x2 * b) // c + 1):
                con_lai = m - x1 * a - x2 * b - x3 * c
                if con_lai % d == 0:
                    out.append(f"{x1} {x2} {x3} {con_lai // d}")
    print(len(out))                    # sửa: khi chấm chỉ in dòng cuối – số cách đổi

main()
