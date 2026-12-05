# PTBT - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 47: code py
T = int(input())

for _ in range(T):
    n = int(input())

    a = [tuple(map(int, input().split())) for _ in range(n)]
    a.sort()

    ans = n

    for m in range(1, n + 1):
        used = [False] * n
        ok = True

        for t in range(1, 11):
            for _ in range(m):
                ids = [
                    i for i in range(n)
                    if not used[i] and a[i][0] <= t
                ]

                if not ids:
                    break

                id = min(ids, key=lambda i: a[i][1])

                if a[id][1] < t:
                    ok = False
                    break

                used[id] = True

            if not ok:
                break

        if ok and all(used):
            ans = m
            break

    print(ans)
