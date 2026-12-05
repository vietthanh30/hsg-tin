# NGHT - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 31: code py
NEG = -10**9

n = int(input())
z = [int(input()) for _ in range(n)]

ok1 = [[True] * 16 for _ in range(16)]
ok2 = [[True] * 16 for _ in range(16)]

for a in range(16):
    for b in range(16):
        for r in range(4):
            if not ((a >> r) & 1):
                continue

            if r >= 2 and ((b >> (r - 2)) & 1):
                ok1[a][b] = False

            if r <= 1 and ((b >> (r + 2)) & 1):
                ok1[a][b] = False

            if r > 0 and ((b >> (r - 1)) & 1):
                ok2[a][b] = False

            if r < 3 and ((b >> (r + 1)) & 1):
                ok2[a][b] = False

dp = {(0, 0): (0, 1)}

for x in z:
    al = 15

    if x:
        al ^= 1 << (x - 1)

    nd = {}

    for (p2, p1), (v, c) in dp.items():
        for m in range(16):
            if m & ~al:
                continue

            if not ok1[m][p1]:
                continue

            if not ok2[m][p2]:
                continue

            nv = v + m.bit_count()
            key = (p1, m)

            if key not in nd or nv > nd[key][0]:
                nd[key] = (nv, c)
            elif nv == nd[key][0]:
                nd[key] = (nv, nd[key][1] + c)

    dp = nd

mx = max(v for v, c in dp.values())
ways = sum(c for v, c in dp.values() if v == mx)

print(mx, ways)
