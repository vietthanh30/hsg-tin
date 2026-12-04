n = int(input())

x = n // 2      # số chẵn
y = n - x       # số lẻ

u = x * (x - 1) // 2 + x    # a, b cùng chẵn
v = x * y                   # một số chẵn, một số lẻ

print(u + v)
