# TIMUOC - code Python (Phần 2, 07-so-hoc)
import math
n = int(input())
r = math.isqrt(n)
d = 0
for i in range(1, r + 1):        # bắt đầu từ 1 (cặp ước 1 và n)
    if n % i == 0:
        d += 2
if r * r == n:
    d -= 1
print(d)
