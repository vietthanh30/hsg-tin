# TONGSLUOC - code Python (Phần 2, 07-so-hoc)
import sys

def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = list(map(int, data[1:1 + n]))
    M = max(a)
    cnt = [0] * (M + 1)
    for x in a:
        cnt[x] += 1
    # S = tổng d(a_i) = tổng theo k của (số phần tử chia hết cho k)
    # cnt[k::k] là list các cnt[k], cnt[2k], ... — sum chạy bằng C nên rất nhanh
    print(sum(sum(cnt[k::k]) for k in range(1, M + 1)))

main()
