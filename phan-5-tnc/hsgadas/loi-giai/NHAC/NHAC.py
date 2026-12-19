n = int(input())
a = list(map(int, input().split()))

# Bài ngắn ghi trước; cùng thời lượng thì mã số nhỏ ghi trước
b = sorted((a[i], i + 1) for i in range(n))

# d: thời gian tìm và phát bài đang xét
d = 0
tong = 0
for t, ma in b:
    d += t
    tong += d
    print(ma, d)

print(tong)
