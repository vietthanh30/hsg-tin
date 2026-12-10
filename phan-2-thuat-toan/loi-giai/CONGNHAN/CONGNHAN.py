# CONGNHAN - code Python (Phần 2, 02-xu-ly-so-lon)
import sys

def to_digits(s):                 # xâu -> list chữ số, ĐẢO NGƯỢC (hàng đơn vị ở chỉ số 0)
    return [ord(c) - 48 for c in reversed(s)]

def to_str(d):                    # list chữ số đảo ngược -> xâu, bỏ số 0 vô nghĩa ở đầu
    while len(d) > 1 and d[-1] == 0:
        d.pop()
    return "".join(map(str, reversed(d)))

def cong(a, b):
    n = max(len(a), len(b))
    c = []
    rem = 0
    for i in range(n):
        x = (a[i] if i < len(a) else 0) + (b[i] if i < len(b) else 0) + rem
        c.append(x % 10)
        rem = x // 10
    c.append(rem)
    return c

def nhan(a, b):
    c = [0] * (len(a) + len(b) + 1)  # tích có tối đa len(a) + len(b) chữ số
    for i, x in enumerate(a):
        if x == 0:
            continue
        for j, y in enumerate(b):
            c[i + j] += x * y        # cộng dồn, xử lý nhớ một lần ở cuối
    for i in range(len(c) - 1):
        c[i + 1] += c[i] // 10
        c[i] %= 10
    return c

m, n = sys.stdin.read().split()
a, b = to_digits(m), to_digits(n)
print(to_str(cong(a, b)))
print(to_str(nhan(a, b)))
# Trong Python: x, y = int(m), int(n); print(x + y); print(x * y)
