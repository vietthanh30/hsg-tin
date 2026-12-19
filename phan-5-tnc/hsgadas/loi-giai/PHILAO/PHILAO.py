n, m = map(int, input().split())
a = list(map(int, input().split()))

print(sum(a) - n * min(a))

# Nếu chỉ cưa i cây cao nhất (tổng độ cao s) ở độ cao h thì được s - i * h mét,
# cần s - i * h >= m nên h <= (s - m) // i. Lấy h lớn nhất trong mọi cách chọn i
a.sort(reverse=True)
ans = -1
s = 0
i = 0
for x in a:
    s += x
    i += 1
    if s >= m:
        h = (s - m) // i
        if h > ans:
            ans = h

print(ans)
