# SQRT - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 7: code py
n = int(input())
a = list(map(int, input().split()))

ans = 0

for x in a:
    k = 1
    while k * k <= x:
        if k * k == x:
            ans += 1
            break
        k += 1

print(ans)
