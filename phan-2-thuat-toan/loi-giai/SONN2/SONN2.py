# SONN2 - code Python (Phần 2, 04-mang-dem-map)
import sys, os
from collections import Counter

def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = list(map(int, data[1:1 + n]))
    d = Counter(a)                    # d[x] = số lần xuất hiện của x (khóa âm, lớn tùy ý)

    ung_vien = [x for x, c in d.items() if c == 1]
    print(min(ung_vien) if ung_vien else "khong")

main()
