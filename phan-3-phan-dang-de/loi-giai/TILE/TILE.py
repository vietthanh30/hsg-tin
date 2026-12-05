# TILE - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 15: code py
MOD = 998244853

n, a, b, c = map(int, input().split())

f0 = 1
f1 = 0
f2 = 0

for i in range(1, n + 1):
    f3 = a * f0 % MOD

    if i >= 2:
        f3 = (f3 + b * f1) % MOD

    if i >= 3:
        f3 = (f3 + c * f2) % MOD

    f2 = f1
    f1 = f0
    f0 = f3

print(f0)
