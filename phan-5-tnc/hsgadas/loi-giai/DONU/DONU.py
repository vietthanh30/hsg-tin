n, k = map(int, input().split())
s = input().strip()

# trai[i]: số kí tự 1 liên tiếp kết thúc ngay trước vị trí i, phai[i]: bắt đầu từ vị trí i
trai = [0] * (n + 1)
phai = [0] * (n + 1)
for i in range(n):
    if s[i] == '1':
        trai[i + 1] = trai[i] + 1
for i in range(n - 1, -1, -1):
    if s[i] == '1':
        phai[i] = phai[i + 1] + 1

# Đổi đoạn [i, i + k - 1] thành toàn 1 rồi nối với hai bên
ans = 0
for i in range(n - k + 1):
    ans = max(ans, trai[i] + k + phai[i + k])

print(ans)
