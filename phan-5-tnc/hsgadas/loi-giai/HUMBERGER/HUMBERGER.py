import sys

# Đọc mọi bộ dữ liệu đến hết file, mỗi bộ gồm 8 phần tử
d = sys.stdin.read().split()

for i in range(0, len(d), 8):
    s = d[i]
    m, n, k, t1, t2, t3, r = map(int, d[i + 1:i + 8])

    # Số miếng mỗi loại cần cho một chiếc bánh
    b = s.count('B')
    x = s.count('X')
    p = s.count('P')

    # Chặt nhị phân số bánh: có sẵn tối đa 10^9 miếng, mua thêm tối đa 10^12 miếng
    l = 0
    h = 2 * 10 ** 12
    while l < h:
        mid = (l + h + 1) // 2
        tien = max(0, b * mid - m) * t1 + max(0, x * mid - n) * t2 + max(0, p * mid - k) * t3
        if tien <= r:
            l = mid
        else:
            h = mid - 1

    print(l)
