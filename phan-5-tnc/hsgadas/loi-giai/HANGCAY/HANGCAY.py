n, m = map(int, input().split())

# Mảng hiệu: vòi nước tưới đoạn [l, r] thì d[l] tăng 1, d[r + 1] giảm 1
d = [0] * (n + 2)
for i in range(m):
    x, r = map(int, input().split())
    d[max(1, x - r)] += 1
    d[min(n, x + r) + 1] -= 1

# Cộng dồn d được số vòi tưới tới cây i
voi = 0
ans = 0
for i in range(1, n + 1):
    voi += d[i]
    if voi > 0:
        ans += 1

print(ans)
