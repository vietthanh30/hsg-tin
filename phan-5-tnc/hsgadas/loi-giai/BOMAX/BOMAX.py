n = int(input())
a = list(map(int, input().split()))

# Cửa sổ 3 phần tử kết thúc tại i: thêm a[i], bỏ a[i - 3]
s = a[0] + a[1] + a[2]
ans = s
cuoi = 2
for i in range(3, n):
    s += a[i] - a[i - 3]
    if s > ans:
        ans = s
        cuoi = i

print(ans)
print(cuoi - 1, cuoi + 1)
