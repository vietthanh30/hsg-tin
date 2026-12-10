# QUERY - code Python (Phần 2, 14-ctdl-nang-cao)
import sys

def main():
    data = sys.stdin.buffer.read().split()
    n, m = int(data[0]), int(data[1])
    size = 1
    while size < n:
        size *= 2
    ST = [0] * (2 * size)              # lá của phần tử i (1..n) nằm ở ST[size + i - 1]
    out = []
    pos = 2
    for _ in range(m):
        c, u, v = data[pos], int(data[pos + 1]), int(data[pos + 2])
        pos += 3
        if c == b"S":
            i = size + u - 1
            ST[i] = v
            i //= 2
            while i:                   # đi ngược lên gốc, cập nhật max
                ST[i] = max(ST[2 * i], ST[2 * i + 1])
                i //= 2
        else:
            l, r = size + u - 1, size + v  # nửa mở [l, r)
            res = 0
            while l < r:
                if l & 1:
                    res = max(res, ST[l]); l += 1
                if r & 1:
                    r -= 1; res = max(res, ST[r])
                l //= 2; r //= 2
            out.append(res)
    print("\n".join(map(str, out)))

main()
