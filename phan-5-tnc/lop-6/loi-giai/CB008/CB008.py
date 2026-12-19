# Chia n cho d chừng nào còn chia hết, mỗi lần chia ghi lại d
def phan_tich(n):
    ds = []
    d = 2
    while d * d <= n:
        while n % d == 0:
            ds.append(d)
            n //= d
        d += 1

    # Phần còn lại lớn hơn 1 là một thừa số nguyên tố
    if n > 1:
        ds.append(n)
    print(*ds)


n = int(input())

phan_tich(n)
