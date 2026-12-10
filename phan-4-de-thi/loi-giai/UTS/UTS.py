x = int(input())

# Ước nhỏ nhất p > 1 của x cho ước thực sự lớn nhất x / p
ans = 1
i = 2
while i * i <= x:
    if x % i == 0:
        ans = x // i
        break
    i += 1

print(ans)
