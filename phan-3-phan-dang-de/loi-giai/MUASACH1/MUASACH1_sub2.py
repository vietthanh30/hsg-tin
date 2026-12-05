# MUASACH1 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 42: code py
n, k = map(int, input().split())

a = list(map(int, input().split()))

for _ in range(k):
    S = int(input())
    ans = 0

    for l in range(n):
        sm = 0
        mx = 0

        for r in range(l, n):
            sm += a[r]
            mx = max(mx, a[r])

            cost = sm - (mx + 1) // 2

            if cost <= S:
                ans = max(ans, r - l + 1)

    print(ans)
