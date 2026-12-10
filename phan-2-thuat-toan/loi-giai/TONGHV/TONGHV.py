# TONGHV - code Python (Phần 2, 03-cong-thuc-toan-hoc)
import math
s = input().strip()
n = len(s)
tong_cs = sum(map(int, s))
# mỗi chữ số đứng ở mỗi vị trí đúng (n-1)! lần
print(math.factorial(n - 1) * tong_cs * int("1" * n))
