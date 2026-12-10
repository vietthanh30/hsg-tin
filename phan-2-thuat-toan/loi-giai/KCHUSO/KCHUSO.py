# KCHUSO - code Python (Phần 2, 07-so-hoc)
import sys
m, n, k = map(int, sys.stdin.read().split())
d = 10 ** k
s = 1
for i in range(n):
    s = s * (m % d) % d          # giữ s < 10^k sau mỗi bước
print(str(s).zfill(k))           # thêm '0' vào trước cho đủ k chữ số
# Python có sẵn lũy thừa nhanh: s = pow(m, n, d)  — O(log n) thay vì O(n)
