from math import isqrt
from itertools import permutations

R = [tuple(map(int, input().split())) for _ in range(3)]

ans = -1

# Thử mọi thứ tự và mọi cách xoay của 3 hình
for p in permutations(range(3)):
    for mask in range(8):
        w = [0] * 3
        h = [0] * 3

        for i in range(3):
            a, b = R[p[i]]

            if (mask >> i) & 1:
                a, b = b, a

            w[i] = a
            h[i] = b

        # Kiểu 1: ba hình xếp thành một hàng, cùng chiều cao
        if h[0] == h[1] == h[2]:
            ans = max(ans, isqrt((w[0] + w[1] + w[2]) ** 2 + h[0] ** 2))

        # Kiểu 2: hình 0 đứng riêng, hình 1 và 2 chồng lên nhau
        if w[1] == w[2] and h[1] + h[2] == h[0]:
            ans = max(ans, isqrt((w[0] + w[1]) ** 2 + h[0] ** 2))

print(ans)
