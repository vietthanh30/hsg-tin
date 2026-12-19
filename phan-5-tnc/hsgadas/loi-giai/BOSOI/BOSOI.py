n, k, m = map(int, input().split())

# Mô phỏng từng lượt, tong: tổng số sỏi ở các ô đứng trước ô i
a = [0] * (n + 1)
for luot in range(k):
    tong = 0
    for i in range(1, n + 1):
        if i <= 2:
            a[i] += 1
        else:
            a[i] += tong
        tong += a[i]

print(a[m])
