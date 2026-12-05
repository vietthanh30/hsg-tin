# CARD - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 11: code py
from collections import deque

n = int(input())
q = deque(map(int, input().split()))

while len(q) >= 2:
    x = q.popleft()
    y = q.popleft()

    if x > y:
        q.appendleft(x)
    elif x < y:
        q.appendleft(y)

if not q:
    print(0)
else:
    print(q[0])
