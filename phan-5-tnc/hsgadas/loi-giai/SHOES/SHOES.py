n, d = map(int, input().split())
s = list(map(int, input().split()))

# Sắp xếp rồi ghép hai chiếc kề nhau nếu được, không được thì bỏ chiếc nhỏ hơn
s.sort()
ans = 0
i = 0
while i < n - 1:
    if s[i + 1] - s[i] <= d:
        ans += 1
        i += 2
    else:
        i += 1

print(ans)
