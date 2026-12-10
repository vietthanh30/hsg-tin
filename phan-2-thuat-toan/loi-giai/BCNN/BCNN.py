# BCNN - code Python (Phần 2, 07-so-hoc)
import math
m, n = map(int, input().split())
g = math.gcd(m, n)
print(m // g * n if g else 0)    # chia trước rồi nhân; Python >= 3.9 có math.lcm(m, n)
