# CARD - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 12: code py
n = int(input())
a = map(int, input().split())

cur = 0

for x in a:
    if cur == 0:
        cur = x
    elif cur == x:
        cur = 0
    else:
        cur = max(cur, x)

print(cur)
