def ucln(a, b):
    while b != 0:
        a, b = b, a % b
    return a


# UCLN của ba số = UCLN(UCLN(a, b), c)
def ucln3(a, b, c):
    return ucln(ucln(a, b), c)


a, b, c = map(int, input().split())

print(ucln3(a, b, c))
