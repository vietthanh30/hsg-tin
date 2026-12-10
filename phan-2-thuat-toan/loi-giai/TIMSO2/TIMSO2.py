# TIMSO2 - code Python (Phần 2, 03-cong-thuc-toan-hoc)
k = int(input())

if k % 4 == 0:
    a = (k // 4) * 10 - 1
else:
    if k % 4 == 1:
        a = (k // 4) * 10 + 1
    if k % 4 == 2:
        a = (k // 4) * 10 + 3
    if k % 4 == 3:
        a = (k // 4) * 10 + 7
print(a)
