import sys
input = sys.stdin.readline

n, q = map(int, input().split())
a = list(map(int, input().split()))

# s[i]: tổng a[1..i] lúc đầu
s = [0] * (n + 1)
for i in range(n):
    s[i + 1] = s[i] + a[i]

# Mảng hiệu d của phần tăng thêm: b1 quản lí d[i], b2 quản lí d[i] * (i - 1)
b1 = [0] * (n + 2)
b2 = [0] * (n + 2)


def cap_nhat(i, x):
    y = x * (i - 1)
    while i <= n:
        b1[i] += x
        b2[i] += y
        i += i & -i


# Tổng phần tăng thêm của các phần tử 1..i
def tang(i):
    t1 = t2 = 0
    j = i
    while j > 0:
        t1 += b1[j]
        t2 += b2[j]
        j -= j & -j
    return t1 * i - t2


for _ in range(q):
    t = list(map(int, input().split()))
    if t[0] == 1:
        cap_nhat(t[1], t[3])
        cap_nhat(t[2] + 1, -t[3])
    else:
        l, r = t[1], t[2]
        print(s[r] - s[l - 1] + tang(r) - tang(l - 1))
