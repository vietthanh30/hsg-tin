n = int(input())
a = list(map(int, input().split()))

# Đoạn (l, r) có tổng 0 khi hai tổng tiền tố s[l - 1] và s[r] bằng nhau
cnt = {0: 1}
s = 0
ans = 0
for x in a:
    s += x
    ans += cnt.get(s, 0)
    cnt[s] = cnt.get(s, 0) + 1

print(ans)
