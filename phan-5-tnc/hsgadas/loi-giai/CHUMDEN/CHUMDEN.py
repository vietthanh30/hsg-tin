n, k = map(int, input().split())
a = list(map(int, input().split()))

# s: số chùm lẻ trong a[1..i], cnt[v]: số tổng tiền tố đã gặp bằng v
cnt = [0] * (n + 1)
cnt[0] = 1
s = 0
ans = 0
for x in a:
    s += x % 2
    if s >= k:
        ans += cnt[s - k]
    cnt[s] += 1

print(ans)
