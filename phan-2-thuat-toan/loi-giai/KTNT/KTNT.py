# KTNT - code Python (Phần 2, 07-so-hoc)
import math
def ktnt(a):                     # chỉ thử các số dạng 6k ± 1
    if a < 2:
        return False
    if a == 2 or a == 3:
        return True
    if a % 2 == 0 or a % 3 == 0:
        return False
    for j in range(5, math.isqrt(a) + 1, 6):
        if a % j == 0 or a % (j + 2) == 0:
            return False
    return True

print("co" if ktnt(int(input())) else "khong")
