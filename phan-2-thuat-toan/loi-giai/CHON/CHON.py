# CHON - code Python (Phần 2, 09-sap-xep-tim-kiem-nhi-phan)
import sys, os

def main():
    lines = sys.stdin.read().splitlines()
    n = int(lines[0])
    a = []
    for i in range(1, n + 1):
        to, ti = map(int, lines[2 * i].split())
        a.append((-(to + ti), -ti, i, lines[2 * i - 1]))   # khóa đặt trước, họ tên cuối
    a.sort()                               # tuple so sánh lần lượt từng thành phần
    out = []
    for _, _, stt, ht in a[:3]:
        out.append(str(stt))
        out.append(ht)
    print("\n".join(out))

main()
