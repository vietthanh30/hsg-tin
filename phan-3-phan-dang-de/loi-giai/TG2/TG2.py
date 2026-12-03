# TG2 - Thời gian (HSG9 Hà Nội 2022-2023, bài 1)
# Mỗi thí sinh bắt đầu lúc 8:00, kết thúc sau T phút: đổi 8*60 + T phút ra giờ:phút.
import sys, os

def main():
    if os.path.exists("TG2.INP"):
        sys.stdin = open("TG2.INP"); sys.stdout = open("TG2.OUT", "w")
    d = list(map(int, sys.stdin.read().split()))
    n = d[0]
    out = []
    for t in d[1:1 + n]:
        p = 8 * 60 + t
        out.append(f"{p // 60:02d}:{p % 60:02d}")
    print("\n".join(out))

main()
