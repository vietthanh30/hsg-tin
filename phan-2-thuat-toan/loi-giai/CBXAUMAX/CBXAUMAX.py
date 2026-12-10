# CBXAUMAX - code Python (Phần 2, 01-ky-thuat-can-luu-y)
import sys, os

def main():
    input = sys.stdin.readline
    n = int(input())
    a = [input().rstrip("\r\n") for _ in range(n)]

    vt_max = 0                                   # chỉ số xâu lớn nhất
    for i in range(1, n):
        if a[i] > a[vt_max]:
            vt_max = i
    dmax = 0                                     # chỉ số xâu dài nhất (gặp trước thì giữ)
    for i in range(1, n):
        if len(a[i]) > len(a[dmax]):
            dmax = i
    print(a[vt_max])
    print(a[dmax])
    # Cách ngắn: print(max(a)); print(max(a, key=len))  — max trả về phần tử ĐẦU TIÊN đạt max

main()
