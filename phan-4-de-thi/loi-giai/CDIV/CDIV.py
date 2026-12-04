# CDIV - Tìm ước chung lớn nhất. Đếm theo ước: d lớn nhất có ít nhất 2 bội trong mảng.
# Với mỗi d, sum(cnt[d::d]) đếm số phần tử là bội của d (cắt lát chạy ở tốc độ C).
import sys, os

def main():
    if os.path.exists("CDIV.INP"):
        sys.stdin = open("CDIV.INP"); sys.stdout = open("CDIV.OUT", "w")
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = list(map(int, data[1:n + 1]))
    M = max(a)
    cnt = [0] * (M + 1)
    for x in a:
        cnt[x] += 1
    for d in range(M, 0, -1):
        if sum(cnt[d::d]) >= 2:
            print(d)
            return

main()
