# SQRT - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 8: code py
from math import isqrt

n = int(input())
a = list(map(int, input().split()))

ans = 0

for x in a:
    r = isqrt(x)
    if r * r == x:
        ans += 1

print(ans)
