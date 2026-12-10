# CONGSLN - code Python (Phần 2, 02-xu-ly-so-lon)
import sys

def cong(a, b):
    n = max(len(a), len(b))
    a, b = a.zfill(n), b.zfill(n)
    nho = 0
    c = []
    for i in range(n - 1, -1, -1):           # cộng từ phải qua trái
        t = (ord(a[i]) - 48) + (ord(b[i]) - 48) + nho
        nho = t // 10
        c.append(chr(t % 10 + 48))
    if nho > 0:
        c.append("1")
    return "".join(reversed(c))              # gom list rồi đảo: tránh c = ch + c (O(n^2))

a, b = sys.stdin.read().split()
print(cong(a, b))
# Trong Python, cả bài chỉ cần: print(int(a) + int(b))
