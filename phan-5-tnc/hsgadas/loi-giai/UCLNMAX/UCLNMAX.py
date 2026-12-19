n = int(input())
a = list(map(int, input().split()))

M = max(a)
cnt = [0] * (M + 1)
for x in a:
    cnt[x] += 1

# Thử d từ lớn đến nhỏ: d là ước chung của hai số khi dãy có ít nhất hai bội của d
for d in range(M, 0, -1):
    if sum(cnt[d::d]) >= 2:
        print(d)
        break
