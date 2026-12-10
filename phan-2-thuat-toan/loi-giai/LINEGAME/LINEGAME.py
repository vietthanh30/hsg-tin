# LINEGAME - code Python (Phần 2, 10-quy-hoach-dong)
import sys

def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    f = g = 0                    # f[i], g[i] chỉ phụ thuộc f[i-1], g[i-1] -> giữ 2 biến là đủ
    for x in map(int, data[1:1 + n]):
        f, g = max(f, g + x), max(g, f - x)    # gán đồng thời: vế phải dùng giá trị CŨ
    print(max(f, g))

main()
