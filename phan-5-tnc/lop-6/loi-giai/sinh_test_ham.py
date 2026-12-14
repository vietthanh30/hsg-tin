#!/usr/bin/env python3
# Sinh test cho 10 bài hàm lớp 6 (CB001–CB010): 10 test/bài, đáp án tính độc lập trong file này
# (math.gcd, sàng Eratosthenes) rồi đối chiếu với <MA>.cpp và <MA>.py.
#   python3 phan-5-tnc/lop-6/loi-giai/sinh_test_ham.py
import math
import os
import random
import subprocess
import time

ROOT = os.path.dirname(os.path.abspath(__file__))
INC = os.path.join(ROOT, '..', '..', '..', 'scripts', 'include')
BUILD = os.path.join(ROOT, '..', '..', '..', '.build', 'tnc6')
R = random.Random('tnc-lop-6-ham')
MAX = 10 ** 9

# Sàng đến 10^6 để kiểm tra nguyên tố khi sinh test và tính đáp án
SANG = 10 ** 6
NT = bytearray([1]) * (SANG + 1)
NT[0] = NT[1] = 0
for i in range(2, int(SANG ** 0.5) + 1):
    if NT[i]:
        NT[i * i::i] = bytearray(len(NT[i * i::i]))
DS_NT = [i for i in range(SANG + 1) if NT[i]]
LON = [p for p in DS_NT if 20000 <= p <= 31607]  # tích hai số này không vượt quá 10^9


def la_nt(n):
    if n <= SANG:
        return NT[n] == 1
    for p in DS_NT:
        if p * p > n:
            return True
        if n % p == 0:
            return False
    return True


def nt_lon(lo=MAX // 2):
    while True:
        n = R.randint(lo, MAX)
        if la_nt(n):
            return n


def r(lo=1, hi=MAX):
    return R.randint(lo, hi)


def nhieu(cap, k, ham):
    return cap + [ham() for _ in range(k)]


def cap_lon_g(g):
    # Hai số dạng g*x, g*y với x, y nguyên tố cùng nhau, kết quả có UCLN đúng bằng g
    while True:
        x, y = r(1, MAX // g), r(1, MAX // g)
        if math.gcd(x, y) == 1:
            return (g * x, g * y)


P1, P2 = nt_lon(), nt_lon()
FIB = [1, 1]
while FIB[-1] + FIB[-2] <= MAX:
    FIB.append(FIB[-1] + FIB[-2])

CAP = {  # các bài nhập T cặp (a, b)
    1: [[(48, 18), (17, 5)], [(1, 1), (5, 5), (7, 1), (1, 9), (100, 75)],
        [(12, 18), (18, 12), (13, 26), (99, 100)],
        nhieu([], 20, lambda: (r(1, 1000), r(1, 1000))),
        nhieu([], 50, lambda: (r(), r())),
        [(FIB[-1], FIB[-2]), (FIB[-2], FIB[-3])] + nhieu([], 30, lambda: (r(), r())),
        nhieu([(MAX, MAX), (P1, P2), (P1, P1)], 97, lambda: cap_lon_g(r(1, 1000))),
        nhieu([], 100, lambda: (r(), r())),
        nhieu([], 100, lambda: cap_lon_g(r(1, 10 ** 6))),
        nhieu([(MAX, MAX - 1), (MAX - 1, MAX), (1, MAX)], 97, lambda: (r(), r()))],
}
CAP[2] = [[(4, 6), (12, 18)]] + CAP[1][1:]
CAP[4] = [[(8, 15), (12, 18)]] + CAP[1][1:]
CAP[5] = [[(12, 18), (45, 60)], [(1, 1), (5, 5), (7, 1), (1, 9), (100, 75), (6, 3)]] + CAP[1][2:]

SO_NT = [
    [1, 2, 17, 21, 97], [1, 2, 3, 4, 5, 6, 7, 8, 9, 10], [25, 49, 91, 121, 169, 289, 361, 529],
    list(range(90, 110)), nhieu([], 50, lambda: r(1, 10 ** 6)),
    nhieu([999999937, 999999929, 999999893], 47, nt_lon),
    nhieu([31607 ** 2, 31607 * 31627], 48, lambda: R.choice(LON) * R.choice(LON)),  # hợp số có ước nhỏ nhất lớn
    nhieu([MAX, MAX - 1, 999999999], 47, lambda: r()),
    nhieu([], 50, lambda: nt_lon() if R.random() < 0.5 else r()),
    nhieu([], 50, nt_lon),
]

GOLD = [
    [28, 100, 4], [4, 6, 8, 10, 12, 14, 16, 18, 20, 22], list(range(4, 202, 2))[:100],
    nhieu([], 100, lambda: 2 * r(2, 500)), nhieu([], 100, lambda: 2 * r(2, 5 * 10 ** 5)),
    nhieu([10 ** 6, 10 ** 6 - 2], 98, lambda: 2 * r(4 * 10 ** 5, 5 * 10 ** 5)), [],
    nhieu([], 100, lambda: 2 * r(2, 5 * 10 ** 5)), nhieu([], 100, lambda: 2 * r(2, 5 * 10 ** 5)), [],
]


def gold(n):
    for p in DS_NT:
        if NT[n - p]:
            return p


# Thêm các số có p lớn nhất vào test 7 và 10
TOT = sorted(range(4, 10 ** 6 + 1, 2), key=gold, reverse=True)
GOLD[6] = TOT[:100]
GOLD[9] = TOT[:50] + nhieu([], 50, lambda: 2 * r(2, 5 * 10 ** 5))


def bai_cap(k):
    return [f'{len(ds)}\n' + ''.join(f'{a} {b}\n' for a, b in ds) for ds in CAP[k]]


def mot(ds):
    return [f'{len(x)}\n' + ''.join(f'{v}\n' for v in x) for x in ds]


INP = {
    'CB001': bai_cap(1), 'CB002': bai_cap(2), 'CB003': mot(SO_NT), 'CB004': bai_cap(4), 'CB005': bai_cap(5),
    'CB006': [f'{n}\n' for n in [30, 1, 2, 3, 10, 100, 997, 5000, 9973, 10000]],
    'CB007': [f'{a} {b} {c}\n' for a, b, c in [
        (24, 36, 60), (1, 1, 1), (5, 10, 15), (7, 14, 9), (100, 100, 100), (MAX, MAX, MAX),
        (r(), r(), r()), (6 * r(1, MAX // 6), 6 * r(1, MAX // 6), 6 * r(1, MAX // 6)),
        (P1, P1, P2), (1000 * r(1, 10 ** 6), 1000 * r(1, 10 ** 6), 1000 * r(1, 10 ** 6))]],
    'CB008': [f'{n}\n' for n in [360, 1001, 97, 2, 1024, 999999937, MAX, 2 * 3 * 5 * 7 * 11 * 13 * 17 * 19 * 23,
                                  31607 * 31627, 4 * 999983]],
    'CB009': [f'{n}\n' for n in [50, 1, 4, 5, 7, 13, 100, 1000, 9973, 10000]],
    'CB010': mot(GOLD),
}


def dap_an(ma, inp):
    dong = inp.split('\n')
    if ma in ('CB001', 'CB002', 'CB004', 'CB005'):
        out = []
        for s in dong[1:int(dong[0]) + 1]:
            a, b = map(int, s.split())
            g = math.gcd(a, b)
            out.append({'CB001': str(g), 'CB002': str(a * b // g), 'CB004': 'YES' if g == 1 else 'NO',
                        'CB005': f'{a // g} {b // g}'}[ma])
        return '\n'.join(out)
    if ma == 'CB003':
        return '\n'.join('YES' if la_nt(int(s)) else 'NO' for s in dong[1:int(dong[0]) + 1])
    if ma == 'CB010':
        return '\n'.join(str(gold(int(s))) for s in dong[1:int(dong[0]) + 1])
    if ma == 'CB006':
        return str(sum(1 for p in DS_NT if p <= int(dong[0])))
    if ma == 'CB007':
        a, b, c = map(int, dong[0].split())
        return str(math.gcd(a, b, c))
    if ma == 'CB009':
        n = int(dong[0])
        cap = [f'{p} {p + 2}' for p in DS_NT if p + 2 <= n and NT[p + 2]]
        return '\n'.join(cap + [str(len(cap))])
    n = goc = int(dong[0])
    tich = []
    for p in DS_NT:
        if p * p > n:
            break
        mu = 0
        while n % p == 0:
            n //= p
            mu += 1
        if mu:
            tich.append(f'{p}^{mu}' if mu > 1 else str(p))
    if n > 1:
        tich.append(str(n))
    return f'{goc} = ' + ' * '.join(tich)


def kiem_tra(ma, inp):
    dong = inp.split('\n')
    if ma in ('CB001', 'CB002', 'CB003', 'CB004', 'CB005', 'CB010'):
        t = int(dong[0])
        lim = 50 if ma == 'CB003' else 100
        assert 1 <= t <= lim and len(dong) == t + 2
        for s in dong[1:t + 1]:
            v = list(map(int, s.split()))
            if ma == 'CB010':
                assert 4 <= v[0] <= 10 ** 6 and v[0] % 2 == 0
            else:
                assert all(1 <= x <= MAX for x in v)
    elif ma in ('CB006', 'CB009'):
        assert 1 <= int(dong[0]) <= 10 ** 4
    elif ma == 'CB008':
        assert 2 <= int(dong[0]) <= MAX
    else:
        assert all(1 <= x <= MAX for x in map(int, dong[0].split()))


def chay(cmd, inp):
    bd = time.time()
    out = subprocess.run(cmd, input=inp, capture_output=True, text=True, timeout=10).stdout.rstrip('\n')
    return out, time.time() - bd


def main():
    os.makedirs(BUILD, exist_ok=True)
    for ma, ds in INP.items():
        exe = os.path.join(BUILD, ma)
        subprocess.run(['g++', '-std=c++17', '-O2', f'-I{INC}', os.path.join(ROOT, ma, f'{ma}.cpp'), '-o', exe], check=True)
        d = os.path.join(ROOT, ma, 'tests')
        os.makedirs(d, exist_ok=True)
        for f in os.listdir(d):
            os.remove(os.path.join(d, f))
        cham = 0
        for i, inp in enumerate(ds, 1):
            kiem_tra(ma, inp)
            out = dap_an(ma, inp)
            for cmd in ([exe], ['python3', os.path.join(ROOT, ma, f'{ma}.py')]):
                kq, tg = chay(cmd, inp)
                assert kq == out, (ma, i, cmd[-1])
                cham = max(cham, tg)
            open(os.path.join(d, f'{i:02d}.inp'), 'w').write(inp)
            open(os.path.join(d, f'{i:02d}.out'), 'w').write(out + '\n')
        print(f'{ma}: {len(ds)} test, C++ và Python khớp đáp án, chạy lâu nhất {cham:.2f}s')


if __name__ == '__main__':
    main()
