# CSCC - code Python (Phần 2, 03-cong-thuc-toan-hoc)
n = int(input())
if n == 0:
    print(1)
else:
    print([6, 8, 4, 2][n % 4])        # chu kỳ 8, 4, 2, 6 tương ứng n % 4 = 1, 2, 3, 0
