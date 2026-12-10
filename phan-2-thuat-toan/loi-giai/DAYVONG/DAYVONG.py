# DAYVONG - code Python (Phần 2, 05-doan-con)
import sys

def main():
    data = sys.stdin.buffer.read().split()
    n, k = int(data[0]), int(data[1])
    a = [0] + list(map(int, data[2:2 + n]))
    a = a + a[1:]                                 # gấp đôi: a[n+i] = a[i]
    s = sum(a[1:k + 1])
    maxx = s
    for i in range(2, n + 1):                     # n điểm bắt đầu trên vòng tròn
        s = s - a[i - 1] + a[i + k - 1]
        if s > maxx:
            maxx = s
    print(maxx)

main()
