# TONGHV - code Python (Phần 2, 03-cong-thuc-toan-hoc)
import math
s = input().strip()
n = len(s)
tong_cs = sum(map(int, s))
# mỗi chữ số đứng ở mỗi vị trí đúng (n-1)! lần
tong = math.factorial(n - 1) * tong_cs * int("1" * n)
# sửa: có chữ số 0 thì bỏ các hoán vị có 0 đứng đầu (không còn n chữ số) –
# tổng của chúng là tổng hoán vị của n - 1 chữ số còn lại
if '0' in s and n > 1:
    tong -= math.factorial(n - 2) * tong_cs * int("1" * (n - 1))
print(tong)
