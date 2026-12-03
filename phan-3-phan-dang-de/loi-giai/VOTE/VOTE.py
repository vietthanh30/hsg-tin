# VOTE - Bỏ phiếu. Nối các ô thành chuỗi bytes n*n, cột j = bang[j::n]: cắt và đếm đều chạy trong C.
import sys

def main():
    import os
    if os.path.exists("VOTE.INP"):
        sys.stdin = open("VOTE.INP", "rb"); sys.stdout = open("VOTE.OUT", "w")
    input = getattr(sys.stdin, "buffer", sys.stdin).readline
    n = int(input())
    hang = []
    for _ in range(n):
        o = input().split()                 # các ô của một phiếu
        h = b"".join(o)                     # thường mỗi ô 1 ký tự -> h dài đúng n
        if len(h) != n:                     # có ô không hợp lệ dài nhiều ký tự
            h = b"".join(b"X" if x == b"X" else b"0" for x in o)
        hang.append(h)
    bang = b"".join(hang)                   # n*n ký tự, ô (i, j) ở vị trí i*n + j
    # bang[j::n] = cột j (cắt bước n). Cắt và đếm đều chạy trong C: nhanh với 25 triệu ô.
    cnt = [bang[j::n].count(b"X") for j in range(n)]
    mx = max(cnt)
    ds = [j + 1 for j in range(n) if cnt[j] == mx]
    print(len(ds), mx)
    print(*ds)

main()
