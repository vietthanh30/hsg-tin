# UOCCP - code Python (Phần 2, 07-so-hoc)
def uoc_cp_lon_nhat(n):
    res = 1
    i = 2
    while i * i <= n:
        d = 0
        k = 1
        while n % i == 0:
            n //= i
            k *= i
            d += 1
        res *= k if d % 2 == 0 else k // i      # số mũ lẻ: bớt đi 1
        i += 1
    return res                  # phần n > 1 còn lại có số mũ 1 -> không nhân

print(uoc_cp_lon_nhat(int(input())))
