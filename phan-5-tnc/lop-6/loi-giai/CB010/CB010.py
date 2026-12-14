def la_nguyen_to(n):
    if n < 2:
        return False
    d = 2
    while d * d <= n:
        if n % d == 0:
            return False
        d += 1
    return True


# Thử p = 2, 3, 4, ... gặp p đầu tiên thỏa mãn thì dừng
def goldbach(n):
    for p in range(2, n // 2 + 1):
        if la_nguyen_to(p) and la_nguyen_to(n - p):
            return p
    return -1


t = int(input())
for _ in range(t):
    n = int(input())
    print(goldbach(n))
