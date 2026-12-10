# PTNS - code Python (Phần 2, 07-so-hoc)
import sys
from array import array

def sang(maxx):
    """p[i] = ước nguyên tố nhỏ nhất của i (p[i] = i nếu i nguyên tố)."""
    p = array("i", range(maxx + 1))
    nho = bytearray([1]) * (int(maxx ** 0.5) + 2)        # sàng nhỏ để lấy các số nguyên tố <= sqrt
    ds = []
    for i in range(2, len(nho)):
        if nho[i]:
            ds.append(i)
            nho[i * i::i] = bytes(len(range(i * i, len(nho), i)))
    # gán từ số nguyên tố LỚN tới NHỎ: số nhỏ ghi đè sau cùng -> còn lại ước nhỏ nhất
    for i in reversed(ds):
        k = len(range(i * i, maxx + 1, i))
        p[i * i::i] = array("i", [i]) * k
    return p

def ptts(n, p):                 # tổng số mũ khi phân tích n
    d = 0
    while n > 1:
        d += 1
        n //= p[n]
    return d

def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = set(map(int, data[1:1 + n]))      # chỉ cần xét mỗi giá trị một lần
    p = sang(max(a))                      # sàng tới max(a) (<= 5*10^6)
    print(max(ptts(x, p) for x in a))

main()
