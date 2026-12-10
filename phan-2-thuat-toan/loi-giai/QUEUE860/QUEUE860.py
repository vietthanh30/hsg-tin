# QUEUE860 - code Python (Phần 2, 12-stack-queue-deque)
import sys
from collections import deque

def xuli():
    data = sys.stdin.read().split()
    k = int(data[0])
    pos = 1
    q = deque()                        # append: vào cuối hàng; popleft: ra ở đầu hàng
    out = []
    for _ in range(k):
        a = data[pos]; pos += 1
        if a == "0":
            q.append(data[pos]); pos += 1
            out.append(" ".join(q))
        else:
            if not q:
                out.append("-1")
                break
            dau = q.popleft()
            out.append(" ".join([dau, *q]))
    print("\n".join(out))

xuli()
