# SO - code Python (Phần 2, 02-xu-ly-so-lon)
import sys
a, b = sys.stdin.read().split()          # đọc dạng XÂU

# Cách 1: mô phỏng — thêm '0' vào đầu xâu ngắn hơn rồi so sánh xâu
n = max(len(a), len(b))
a2, b2 = a.zfill(n), b.zfill(n)          # zfill: thêm '0' bên trái cho đủ n ký tự
print(1 if a2 > b2 else (-1 if a2 < b2 else 0))

# Cách 2 (Python): so sánh độ dài trước, bằng nhau thì so sánh xâu — không cần đổi sang số
# Cách 3 (Python): x, y = int(a), int(b); print((x > y) - (x < y))
