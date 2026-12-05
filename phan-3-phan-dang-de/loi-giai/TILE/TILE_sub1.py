# TILE - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 14: code py
MOD = 998244853

n, a, b, c = map(int, input().split())

f = [0] * (n + 1)
f[0] = 1

for i in range(1, n + 1):
    f[i] = a * f[i - 1] % MOD

    if i >= 2:
        f[i] = (f[i] + b * f[i - 2]) % MOD

    if i >= 3:
        f[i] = (f[i] + c * f[i - 3]) % MOD

print(f[n])
