# DEMBOI - code Python (Phần 2, 03-cong-thuc-toan-hoc)
import sys
data = sys.stdin.read().split()
t = int(data[0])
out = []
for i in range(1, t + 1):
    n = int(data[i])
    out.append(n // 3 + n // 5 - n // 15)
print("\n".join(map(str, out)))
