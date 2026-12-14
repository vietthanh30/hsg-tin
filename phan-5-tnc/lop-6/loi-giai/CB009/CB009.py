def la_nguyen_to(n):
    if n < 2:
        return False
    d = 2
    while d * d <= n:
        if n % d == 0:
            return False
        d += 1
    return True


# Cặp (p, p + 2) với p + 2 <= n
def in_sinh_doi(n):
    dem = 0
    for p in range(2, n - 1):
        if la_nguyen_to(p) and la_nguyen_to(p + 2):
            print(p, p + 2)
            dem += 1
    return dem


n = int(input())

dem = in_sinh_doi(n)
print(dem)
