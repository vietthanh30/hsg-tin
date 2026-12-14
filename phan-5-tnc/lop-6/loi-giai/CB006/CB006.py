def la_nguyen_to(n):
    if n < 2:
        return False
    d = 2
    while d * d <= n:
        if n % d == 0:
            return False
        d += 1
    return True


# Đếm các số nguyên tố từ 2 đến n
def dem_nguyen_to(n):
    dem = 0
    for i in range(2, n + 1):
        if la_nguyen_to(i):
            dem += 1
    return dem


n = int(input())

print(dem_nguyen_to(n))
