# TODASO - code Python (Phần 2, 03-cong-thuc-toan-hoc)
n = int(input())
ssh = (n + 1) // 2               # dãy vị trí lẻ: 1, 4, 7, ...
sc = 1 + 3 * (ssh - 1)
s1 = (1 + sc) * ssh // 2

ssh = n // 2                     # dãy vị trí chẵn: 2, 5, 8, ...
sc = 2 + 3 * (ssh - 1)
s2 = (2 + sc) * ssh // 2
print(s1 + s2)
