from fractions import Fraction
from itertools import permutations

x = int(input())
y = int(input())
z = int(input())

v = sorted([x, y, z])

best = None
ans = -1

# Thử các hoán vị theo thứ tự từ điển, bỏ hoán vị có mẫu bằng 0
for a, b, c in permutations(v):
    if c == 0:
        continue

    gt = Fraction(a * c + b, c)

    if best is None or gt > best:
        best = gt
        ans = (a, b, c)

if best is None:
    print(-1)
else:
    print(*ans)
