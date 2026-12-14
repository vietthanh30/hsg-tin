# Chia n cho d chừng nào còn chia hết, đếm số mũ
def phan_tich(n):
    goc = n
    ds = []
    d = 2
    while d * d <= n:
        if n % d == 0:
            mu = 0
            while n % d == 0:
                n //= d
                mu += 1
            if mu > 1:
                ds.append(str(d) + '^' + str(mu))
            else:
                ds.append(str(d))
        d += 1

    # Phần còn lại lớn hơn 1 là một thừa số nguyên tố
    if n > 1:
        ds.append(str(n))
    print(goc, '=', ' * '.join(ds))


n = int(input())

phan_tich(n)
