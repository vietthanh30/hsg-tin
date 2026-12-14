def ucln(a, b):
    while b != 0:
        a, b = b, a % b
    return a


# bcnn(a, b) * ucln(a, b) = a * b
def bcnn(a, b):
    return a // ucln(a, b) * b


t = int(input())
for _ in range(t):
    a, b = map(int, input().split())
    print(bcnn(a, b))
