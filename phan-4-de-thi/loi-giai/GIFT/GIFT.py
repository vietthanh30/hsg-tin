import sys

input = sys.stdin.readline

n, k = map(int, input().split())
a = [int(input()) for _ in range(n)]

V = max(a)
bit = [0] * (V + 1)    # cây Fenwick lưu max f theo giá trị

ans = 0

# f = 1 + max f của các quà trước có giá trị <= x - k
for x in a:
    q = x - k
    f = 0

    while q > 0:
        f = max(f, bit[q])
        q -= q & -q

    f += 1

    p = x
    while p <= V:
        bit[p] = max(bit[p], f)
        p += p & -p

    ans = max(ans, f)

print(ans)
