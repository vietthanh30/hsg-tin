# QBHEAP - code Python (Phần 2, 14-ctdl-nang-cao)
import sys, os
import heapq

def main():
    a = []                             # lưu -V để heap min đóng vai heap max
    for s in sys.stdin.read().split():
        if s[0] == "+":
            if len(a) < 15000:
                heapq.heappush(a, -int(s[1:]))
        elif a:
            num = a[0]
            while a and a[0] == num:   # xóa TẤT CẢ phần tử lớn nhất
                heapq.heappop(a)
    res = sorted(set(-x for x in a), reverse=True)   # các giá trị khác nhau, giảm dần
    print(len(res))
    if res:
        print("\n".join(map(str, res)))

main()
