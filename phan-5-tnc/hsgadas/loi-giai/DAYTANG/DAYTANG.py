n = int(input())
c = list(map(int, input().split()))

# d: độ dài dãy con tăng liên tục kết thúc tại i
# Dùng >= để khi bằng nhau thì lấy dãy con cuối cùng
d = 1
best = 1
cuoi = 0
for i in range(1, n):
    if c[i] > c[i - 1]:
        d += 1
    else:
        d = 1
    if d >= best:
        best = d
        cuoi = i

print(best)
print(*c[cuoi - best + 1:cuoi + 1])
