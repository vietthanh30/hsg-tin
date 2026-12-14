def ucln(a, b):
    while b != 0:
        a, b = b, a % b
    return a


def nguyen_to_cung_nhau(a, b):
    return ucln(a, b) == 1


t = int(input())
for _ in range(t):
    a, b = map(int, input().split())
    if nguyen_to_cung_nhau(a, b):
        print('YES')
    else:
        print('NO')
