# Chỉ cần thử các ước d với d * d <= n
def la_nguyen_to(n):
    if n < 2:
        return False
    d = 2
    while d * d <= n:
        if n % d == 0:
            return False
        d += 1
    return True


t = int(input())
for _ in range(t):
    n = int(input())
    if la_nguyen_to(n):
        print('YES')
    else:
        print('NO')
