n, k = map(int, input().split())
a = list(map(int, input().split()))

# d: số phần tử liên tiếp chia hết cho k kết thúc tại vị trí đang xét
d = 0
ans = 0
for x in a:
    if x % k == 0:
        d += 1
    else:
        d = 0
    ans = max(ans, d)

print(ans)
