# TONGSN - code Python (Phần 2, 01-ky-thuat-can-luu-y)
def xau_thanh_so(x):
    s = 0
    for c in x:
        s = s * 10 + (ord(c) - 48)
    return s                       # Python có sẵn int(x), viết tay để hiểu cách làm

def giai(s):
    res = 0
    t = ""
    for c in s:
        if "0" <= c <= "9":
            t += c
        else:
            if t != "":
                res += xau_thanh_so(t)
            t = ""
    if t != "":                    # đừng quên số ở cuối xâu
        res += xau_thanh_so(t)
    print(res)

giai(input().strip())
