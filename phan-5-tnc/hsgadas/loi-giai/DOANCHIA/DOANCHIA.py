n = int(input())
a = list(map(int, input().split()))

# Tổng a[i..r] chia hết cho n khi hai tổng tiền tố s[i - 1] và s[r] có cùng số dư khi chia cho n
# cnt[d]: số tổng tiền tố đã gặp có số dư d (s[0] = 0)
cnt = [0] * n
cnt[0] = 1
s = 0
ans = 0
for x in a:
    s = (s + x) % n
    ans += cnt[s]
    cnt[s] += 1

print(ans)
