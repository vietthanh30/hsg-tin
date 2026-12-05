# MUASACH1 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 40: code py
n, k = map(int, input().split())

a = list(map(int, input().split()))

for _ in range(k):
    s = int(input())
    ans = 0

    for l in range(n):
        for r in range(l, n):
            total = 0
            mx = 0

            for i in range(l, r + 1):
                total += a[i]
                g = a[i] - a[i] // 2
                mx = max(mx, g)

            if total - mx <= s:
                ans = max(ans, r - l + 1)

    print(ans)
