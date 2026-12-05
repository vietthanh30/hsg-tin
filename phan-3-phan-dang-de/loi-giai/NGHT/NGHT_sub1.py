# NGHT - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 27: code py
from functools import lru_cache

n = int(input())
z = [int(input()) for _ in range(n)]    # sửa: đề cho mỗi số trên một dòng (bản gốc đọc một dòng)

ok1 = [[True] * 16 for _ in range(16)]
ok2 = [[True] * 16 for _ in range(16)]

for a in range(16):
    for b in range(16):
        for r in range(4):
            if not (a >> r & 1):
                continue

            if r >= 2 and (b >> (r - 2) & 1):
                ok1[a][b] = False

            if r <= 1 and (b >> (r + 2) & 1):
                ok1[a][b] = False

            if r > 0 and (b >> (r - 1) & 1):
                ok2[a][b] = False

            if r < 3 and (b >> (r + 1) & 1):
                ok2[a][b] = False


@lru_cache(None)
def solve(i, p2, p1):
    if i == n:
        return 0, 1

    al = 15

    if z[i]:
        al ^= 1 << (z[i] - 1)

    mx = -10**9
    cnt = 0

    for m in range(16):
        if m & ~al:
            continue

        if not ok1[m][p1]:
            continue

        if not ok2[m][p2]:
            continue

        v, c = solve(i + 1, p1, m)
        v += m.bit_count()

        if v > mx:
            mx = v
            cnt = c
        elif v == mx:
            cnt += c

    return mx, cnt


mx, cnt = solve(0, 0, 0)
print(mx, cnt)
