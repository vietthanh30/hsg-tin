# HONSO - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 150: code python
from fractions import Fraction


def tinh(a, b, c):
    global ka, kb, kc, maxkq
    if c == 0:
        return
    else:
        kq = Fraction(a * c + b, c)    # sửa: phân số chính xác thay cho phép chia số thực
        if maxkq is None or kq > maxkq:    # sửa: chưa có hỗn số nào thì nhận luôn
            ka = a
            kb = b
            kc = c
            maxkq = kq


x = int(input())
y = int(input())
z = int(input())
maxkq = None    # sửa: bản gốc lấy 0, sai khi mọi hỗn số đều <= 0
ka = 0
kb = 0
kc = 0
tinh(x, y, z)
tinh(x, z, y)
tinh(y, x, z)
tinh(y, z, x)
tinh(z, x, y)
tinh(z, y, x)
if maxkq is None:
    print(-1)
else:
    print(ka, kb, kc)
