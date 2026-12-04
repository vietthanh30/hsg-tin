n = int(input())
a = list(map(int, input().split()))

M = max(a)

# cnt[v] = số lần v xuất hiện
cnt = [0] * (M + 1)

for x in a:
    cnt[x] += 1

# d lớn nhất có ít nhất 2 bội trong mảng là đáp án; cnt[d::d] = các bội của d
for d in range(M, 0, -1):
    if sum(cnt[d::d]) >= 2:
        print(d)
        break
