n = int(input())
a = list(map(int, input().split()))

# s: tổng a[1..i], nho: tổng tiền tố nhỏ nhất trong s[0..i - 1]
s = 0
nho = 0
ans = a[0]
for x in a:
    s += x
    ans = max(ans, s - nho)
    nho = min(nho, s)

print(ans)
