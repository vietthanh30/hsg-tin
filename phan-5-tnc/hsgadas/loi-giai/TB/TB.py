n = int(input())
a = list(map(int, input().split()))

# Đưa các điểm về 0..M
nho = min(a)
a = [x - nho for x in a]
M = max(a)

# Dùng số nguyên lớn làm mảng bit: bit x của xuoi và bit M - x của nguoc bằng 1 nếu có điểm x
co = ['0'] * (M + 1)
for x in a:
    co[x] = '1'
nguoc = int(''.join(co), 2)
xuoi = int(''.join(reversed(co)), 2)

# Với phiếu giữa x: bit t của hai số sau dịch cho biết có điểm x + t và x - t hay không
# Mỗi x đếm cả t = 0 (chính nó) nên trừ đi 1
ans = 0
for x in a:
    ans += ((xuoi >> x) & (nguoc >> (M - x))).bit_count() - 1

print(ans)
