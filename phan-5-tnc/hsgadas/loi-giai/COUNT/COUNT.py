n = int(input())
a = list(map(int, input().split()))

# cnt[x]: số lần xuất hiện của x
cnt = [0] * (max(a) + 1)
for x in a:
    cnt[x] += 1

print(len(cnt) - cnt.count(0))
print(max(cnt))
