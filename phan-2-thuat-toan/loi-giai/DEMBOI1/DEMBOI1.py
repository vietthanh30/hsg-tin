# DEMBOI1 - code Python (Phần 2, 03-cong-thuc-toan-hoc)
import sys
def main():
    data = sys.stdin.buffer.read().split()     # T tới 10^6: phải đọc/ghi nhanh
    t = int(data[0])
    out = []
    for i in range(t):
        n, m = int(data[1 + 2 * i]), int(data[2 + 2 * i])
        out.append(n // m)
    sys.stdout.write("\n".join(map(str, out)) + "\n")
main()
