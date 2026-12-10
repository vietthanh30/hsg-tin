# STACK - code Python (Phần 2, 12-stack-queue-deque)
import sys, os

def giai():
    data = sys.stdin.read().split()
    n = int(data[0])
    pos = 1
    st = []                            # list dùng làm stack: append = push, pop() = pop
    out = []
    for _ in range(n):
        x = data[pos]; pos += 1
        if x == "0":
            st.append(data[pos]); pos += 1
            out.append(" ".join(st))   # các đĩa từ dưới lên = list từ đầu tới cuối
        else:
            if not st:
                out.append("-1")
                break
            top = st.pop()
            out.append(" ".join([top] + st))
    print("\n".join(out))

def main():
    giai()

main()
