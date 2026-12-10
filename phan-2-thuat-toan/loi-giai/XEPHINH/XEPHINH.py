# XEPHINH - code Python (Phần 2, 03-cong-thuc-toan-hoc)
n = int(input())

def check(x):                          # x tầng cần 3*(3+x)*x/2 que
    return 3 * (3 + x) * x // 2 <= n

L, R, res = 0, 10**9, 0
while L <= R:
    m = (L + R) // 2
    if check(m):
        res = m
        L = m + 1
    else:
        R = m - 1
print(res)
