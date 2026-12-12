from math import isqrt


def la_nt(x):
    if x < 2:
        return False
    for i in range(2, isqrt(x) + 1):
        if x % i == 0:
            return False
    return True


n = int(input())
a = list(map(int, input().split()))

# Đếm các phần tử là số nguyên tố
dem = 0
for x in a:
    if la_nt(x):
        dem += 1

print(dem)
