# XDX - code Python (Phần 2, 03-cong-thuc-toan-hoc)
def giai(n):
    scs = len(str(n))
    d = 0
    for i in range(1, 10 ** ((scs + 1) // 2)):   # nửa đầu có tối đa ceil(scs/2) chữ số
        s = str(i)
        if int(s + s[::-1]) <= n:              # đối xứng độ dài chẵn: 13 -> 1331
            d += 1
        if int(s + s[-2::-1]) <= n:            # đối xứng độ dài lẻ:  13 -> 131
            d += 1
        else:
            break                              # dạng lẻ tăng theo i: từ đây đều > n
    print(d)

giai(int(input()))
