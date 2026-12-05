# CUOCTHI - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 38: code py
n, k, m = map(int, input().split())

a = list(map(int, input().split()))

R = sum((x + k - 1) // k for x in a)
S = sum(a)

r = [((x - 1) % k) + 1 for x in a]
r.sort()

dmx = R - (S + k - 1) // k

d = 0
cost = 0

while d < min(n, dmx) and cost + r[d] <= m:
    cost += r[d]
    d += 1

if d < dmx:
    e = min(dmx - d, (m - cost) // k)
    d += e

cost = sum(r[:min(n, d)])

if d > n:
    cost += (d - n) * k

print(R - d, cost)
