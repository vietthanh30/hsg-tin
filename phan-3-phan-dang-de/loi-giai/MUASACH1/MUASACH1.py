# MUASACH1 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 44: code py
from collections import deque

n, k = map(int, input().split())

a = list(map(int, input().split()))

for _ in range(k):
    S = int(input())

    dq = deque()
    l = 0
    sm = 0
    ans = 0

    for r in range(n):
        sm += a[r]

        while dq and a[dq[-1]] <= a[r]:
            dq.pop()

        dq.append(r)

        while dq and sm - (a[dq[0]] + 1) // 2 > S:    # sửa: thêm "dq and" (cửa sổ rỗng thì dừng, như l <= r ở bản C++)
            if dq[0] == l:
                dq.popleft()

            sm -= a[l]
            l += 1

        ans = max(ans, r - l + 1)

    print(ans)
