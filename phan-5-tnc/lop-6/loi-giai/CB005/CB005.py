def ucln(a, b):
    while b != 0:
        a, b = b, a % b
    return a


# Chia cả tử và mẫu cho UCLN của chúng
def rut_gon(tu, mau):
    g = ucln(tu, mau)
    print(tu // g, mau // g)


t = int(input())
for _ in range(t):
    tu, mau = map(int, input().split())
    rut_gon(tu, mau)
