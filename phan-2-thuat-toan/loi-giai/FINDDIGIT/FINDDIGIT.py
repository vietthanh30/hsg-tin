# FINDDIGIT - code Python (Phần 2, 01-ky-thuat-can-luu-y)
def sub1(a, k):
    parts, length = [], 0
    i = a
    while length < k:              # nối các số a, a+2, a+4, ... tới khi đủ k chữ số
        si = str(i)
        parts.append(si)
        length += len(si)
        i += 2
    s = "".join(parts)             # gom list rồi join: nhanh hơn s = s + si
    print(s[k - 1])

def full(a, k):                    # đủ 100%: nhảy qua từng nhóm số có cùng số chữ số
    i, d = a, len(str(a))
    while True:
        hi = 10 ** d - 1           # số lớn nhất có d chữ số
        last = hi if (hi - i) % 2 == 0 else hi - 1     # số cuối cùng tính chẵn lẻ với i
        cnt = (last - i) // 2 + 1
        if cnt * d >= k:
            num = i + (k - 1) // d * 2
            print(str(num)[(k - 1) % d])
            return
        k -= cnt * d
        i = last + 2
        d += 1

import sys
a, k = map(int, sys.stdin.read().split())
if k <= 10**4:
    sub1(a, k)
else:
    full(a, k)
