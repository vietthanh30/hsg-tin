from math import isqrt


def la_nt(x):
    if x < 2:
        return False
    for i in range(2, isqrt(x) + 1):
        if x % i == 0:
            return False
    return True


n = int(input())

# n có đúng 3 ước khi n = p * p với p là số nguyên tố
p = isqrt(n)
if p * p == n and la_nt(p):
    print(1)
else:
    print(0)
