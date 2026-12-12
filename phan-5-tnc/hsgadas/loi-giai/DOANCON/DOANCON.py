n = int(input())
a = [0] + list(map(int, input().split()))

# Hai con trỏ: đoạn [l, r] luôn gồm các phần tử đôi một khác nhau
# vt[x]: vị trí gần nhất của giá trị x
vt = {}
l = 1
best = 0
dau = 1
for r in range(1, n + 1):
    if a[r] in vt and vt[a[r]] >= l:
        l = vt[a[r]] + 1
    vt[a[r]] = r
    if r - l + 1 > best:
        best = r - l + 1
        dau = l

print(dau)
print(best)
