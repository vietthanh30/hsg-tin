n = int(input())
a = list(map(int, input().split()))

mx = 0
res = []

for x in a:
    mx = max(mx, x)
    res.append(mx)

print(*res)
