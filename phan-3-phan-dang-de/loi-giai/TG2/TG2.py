n = int(input())

for _ in range(n):
    t = int(input())

    tong = 8 * 60 + t
    gio = tong // 60
    phut = tong % 60

    print(f"{gio:02d}:{phut:02d}")
