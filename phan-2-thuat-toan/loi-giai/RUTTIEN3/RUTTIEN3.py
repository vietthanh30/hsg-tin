# RUTTIEN3 - code Python (Phần 2, 11-vet-can-quay-lui)
import sys
data = list(map(int, sys.stdin.read().split()))
m, n = data[0], data[1]
cnt = [1] + [0] * m              # cnt[s] = số cách chọn một số tờ (mỗi tờ tối đa 1 lần) có tổng s
for x in data[2:2 + n]:
    for s in range(m, x - 1, -1):   # duyệt s GIẢM để mỗi tờ chỉ được dùng một lần
        cnt[s] += cnt[s - x]
print(cnt[m])
