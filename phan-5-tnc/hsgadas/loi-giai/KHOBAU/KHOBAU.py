n, k = map(int, input().split())
h = list(map(int, input().split()))

# Sắp xếp rồi trượt cửa sổ [l, r] có b[r] - b[l] <= k
b = sorted(h)
ans = 0
thap = 0
l = 0
for r in range(n):
    while b[r] - b[l] > k:
        l += 1
    if r - l + 1 > ans:
        ans = r - l + 1
        thap = b[l]

# In các cây có chiều cao trong đoạn [thap, thap + k] theo thứ tự ban đầu
print(ans)
print(*[x for x in h if thap <= x <= thap + k])
