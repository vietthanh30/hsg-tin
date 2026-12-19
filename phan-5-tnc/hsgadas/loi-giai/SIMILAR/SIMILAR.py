l, r = map(int, input().split())

# Tổng các chữ số của các số 0..9999
tong = [sum(map(int, str(x))) for x in range(10000)]

# dau[s], cuoi[s]: số nhỏ nhất, lớn nhất trong 0..999 có tổng các chữ số bằng s
dau = [0] * 28
cuoi = [0] * 28
for x in range(1000):
    cuoi[tong[x]] = x
for x in range(999, -1, -1):
    dau[tong[x]] = x

# nho[s], lon[s]: số nhỏ nhất, lớn nhất trong đoạn [l, r] có tổng các chữ số bằng s
nho = [-1] * 100
lon = [-1] * 100


def them(s, x, y):
    if nho[s] == -1:
        nho[s] = x
    lon[s] = y


# Xét từng khối 1000 số có cùng phần đầu h: h * 1000 .. h * 1000 + 999
for h in range(l // 1000, r // 1000 + 1):
    t = sum(map(int, str(h)))
    k = h * 1000
    if l <= k and k + 999 <= r:
        for s in range(28):
            them(t + s, k + dau[s], k + cuoi[s])
    else:
        for x in range(max(l, k), min(r, k + 999) + 1):
            them(t + tong[x - k], x, x)

print(max(y - x for x, y in zip(nho, lon)))
