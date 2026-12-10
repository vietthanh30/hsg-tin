# CPHUONG - code Python (Phần 2, 07-so-hoc)
import math
n = int(input())
x = math.isqrt(n)            # căn nguyên CHÍNH XÁC (Python >= 3.8); int(math.sqrt(n)) có thể lệch với n ~ 10^18
if x * x == n:
    print(n, "la so chinh phuong")
else:
    print(n, "khong la so chinh phuong")
