# SORTTANG - code Python (Phần 2, 09-sap-xep-tim-kiem-nhi-phan)
import sys
data = sys.stdin.buffer.read().split()
n, k = int(data[0]), int(data[1])
a = sorted(map(int, data[2:2 + n]))      # sắp xếp tăng dần
print(a[k - 1])                          # list Python đánh số từ 0
