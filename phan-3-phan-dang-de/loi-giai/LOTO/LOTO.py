# LOTO - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 22: code py
V = 2026

task = int(input())
M, K, C = map(int, input().split())

a = list(map(int, input().split()))

pos = [0] * (V + 1)

for i, x in enumerate(a, 1):
    pos[x] = i

J = int(input())
fr = [0] * (V + 1)
cnt = [0] * 8

for _ in range(J):
    a = list(map(int, input().split()))

    x = 0
    y = 0
    z = 0

    for v in a:
        fr[v] += 1
        p = pos[v]
        if p > 0:
            z += 1

            if p <= K:
                y += 1

            if p < K:
                x += 1

    if y == K:
        g = 1
    elif z == K:
        g = 2
    elif x >= K - 1:
        g = 3
    elif y >= K - 1:
        g = 4
    elif z >= K - 1:
        g = 5
    elif z >= K - 2:
        g = 6
    else:
        g = 7

    cnt[g] += 1

if task == 1:
    print(cnt[C])
else:
    mx = max(fr)
    print(*[i for i in range(1, V + 1) if fr[i] == mx])
