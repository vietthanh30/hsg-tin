# PTBT - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 52: code py
import heapq

T = int(input())

for _ in range(T):
    n = int(input())

    a = [tuple(map(int, input().split())) for _ in range(n)]
    a.sort()

    def ok(m):
        hp = []
        p = 0
        t = 0

        while p < n or hp:
            if not hp:
                t = max(t, a[p][0])

            while p < n and a[p][0] <= t:
                heapq.heappush(hp, a[p][1])
                p += 1

            if hp and hp[0] < t:
                return False

            for _ in range(m):
                if not hp:
                    break

                heapq.heappop(hp)

            if hp:
                t += 1

        return True

    l, r = 1, n

    while l < r:
        m = (l + r) // 2

        if ok(m):
            r = m
        else:
            l = m + 1

    print(l)
