# DAYCON1034 - code Python (Phần 2, 05-doan-con)
import sys, os

def main():
    data = sys.stdin.buffer.read().split()
    n, k = int(data[0]), int(data[1])
    a = [0] + list(map(int, data[2:2 + n]))      # a[1..n], thêm a[0] để đánh số từ 1
    s = sum(a[1:k + 1])                           # s[1]
    maxx = s
    for i in range(2, n - k + 2):                 # s[i] = s[i-1] - a[i-1] + a[i+k-1]
        s = s - a[i - 1] + a[i + k - 1]
        if s > maxx:
            maxx = s
    print(maxx)

main()
