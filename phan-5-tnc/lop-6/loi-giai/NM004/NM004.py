x, y, p = map(int, input().split())

# Tiền thừa = tiền mẹ cho - số bút * giá một bút
thua = x - y * p

print(thua)
