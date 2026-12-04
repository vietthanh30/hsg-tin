a, b, c = map(int, input().split())

r = 1 % c

# Lấy dư sau mỗi phép nhân để số không phình to
for i in range(a, b + 1):
    r = r * i % c

print(r)
