# PSTG - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 35: code py
T = int(input())

for _ in range(T):
    n = int(input())

    if n % 2 == 1:
        a = n // 2
    elif n == 2:
        a = 1
    elif n % 4 == 0:
        a = n // 2 - 1
    else:
        a = n // 2 - 2

    b = n - a

    print(a, b)
