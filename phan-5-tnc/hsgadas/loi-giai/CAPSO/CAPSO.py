import sys

n, s, *a = map(int, sys.stdin.read().split())

# cnt[x]: số phần tử bằng x đứng trước phần tử đang xét
cnt = {}
ans = 0
for x in a:
    ans += cnt.get(s - x, 0)
    cnt[x] = cnt.get(x, 0) + 1

print(ans)
