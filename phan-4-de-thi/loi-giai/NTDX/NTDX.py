def ktnt(a):
    # Miller–Rabin tất định cho a < 3,4·10^14: thử các cơ số 2, 3, 5, 7, 11, 13, 17
    if a < 2:
        return False
    for p in (2, 3, 5, 7, 11, 13, 17):
        if a % p == 0:
            return a == p
    d, s = a - 1, 0
    while d % 2 == 0:
        d //= 2
        s += 1
    for b in (2, 3, 5, 7, 11, 13, 17):
        x = pow(b, d, a)
        if x == 1 or x == a - 1:
            continue
        for _ in range(s - 1):
            x = x * x % a
            if x == a - 1:
                break
        else:
            return False
    return True


x = int(input())

# Sinh số đối xứng từ nửa đầu i: số lẻ chữ số (i + đảo i bỏ chữ số cuối) và chẵn chữ số (i + đảo i)
res = 0
for i in range(1, 100000):
    t = str(i)
    le = int(t + t[-2::-1])
    if le >= x:
        break
    if le > 10 and ktnt(le):
        res += 1
    chan = int(t + t[::-1])
    if chan < x and ktnt(chan):
        res += 1

print(res)
