def la_nguyen_to(n):
    if n < 2:
        return False
    d = 2
    while d * d <= n:
        if n % d == 0:
            return False
        d += 1
    return True


# Đếm các cặp (p, p + 2) cùng là số nguyên tố, với p + 2 <= n
def dem_sinh_doi(n):
    dem = 0
    for p in range(2, n - 1):
        if la_nguyen_to(p) and la_nguyen_to(p + 2):
            dem += 1
    return dem


n = int(input())

print(dem_sinh_doi(n))
