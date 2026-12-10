# NHAN - code Python (Phần 2, 02-xu-ly-so-lon)
import sys

def mul(a, b):                               # a: xâu số lớn, b: số nguyên
    s = []
    carry = 0
    for j in range(len(a) - 1, -1, -1):
        x = (ord(a[j]) - 48) * b + carry
        carry = x // 10
        s.append(chr(x % 10 + 48))
    while carry:
        s.append(chr(carry % 10 + 48))
        carry //= 10
    res = "".join(reversed(s)).lstrip("0")
    return res or "0"                        # a hoặc b bằng 0

a, b = sys.stdin.read().split()
print(mul(a, int(b)))
# Trong Python: print(int(a) * int(b))
