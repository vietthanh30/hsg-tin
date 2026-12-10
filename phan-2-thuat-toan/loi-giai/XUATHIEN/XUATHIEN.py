# XUATHIEN - code Python (Phần 2, 09-sap-xep-tim-kiem-nhi-phan)
import sys, os
from bisect import bisect_left

def main():
    data = sys.stdin.buffer.read().split()
    m, n = int(data[0]), int(data[1])
    a = list(map(int, data[2:2 + m]))
    b = sorted(map(int, data[2 + m:2 + m + n]))
    d = 0
    for x in a:
        j = bisect_left(b, x)             # chỉ số phần tử đầu tiên >= x
        if j < n and b[j] == x:           # kiểm tra j < n: x có thể lớn hơn mọi phần tử
            d += 1
    print(d)
    # Chỉ cần biết "có xuất hiện hay không" thì dùng set còn gọn hơn:
    # s = set(b); print(sum(1 for x in a if x in s))

main()
