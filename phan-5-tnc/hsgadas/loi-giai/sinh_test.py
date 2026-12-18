#!/usr/bin/env python3
# Sinh test cho 11 bài HSG ADAS (NGUYENTO, PHANBIET, DAYTANG, DAYCON, DOANCON, DOANCHIA, SOHOC, MISTAKE, BHK,
# CHIAQUA, HUMBERGER): đáp án tính bằng vét cạn độc lập trong file này rồi đối chiếu với <MA>.cpp và <MA>.py.
#   python3 phan-5-tnc/hsgadas/loi-giai/sinh_test.py [MA ...]   (không ghi mã: sinh lại tất cả)
import os
import random
import subprocess
import sys
from collections import Counter
from itertools import product
from math import gcd

ROOT = os.path.dirname(os.path.abspath(__file__))
INC = os.path.join(ROOT, '..', '..', '..', 'scripts', 'include')
BUILD = os.path.join(ROOT, '..', '..', '..', '.build', 'hsgadas')
R = random.Random('hsg-adas')
RK = random.Random()   # dùng cho bài 7–11, đặt lại hạt giống theo mã bài nên sinh riêng từng bài vẫn ra test cũ


def ghep(*dong):
    return '\n'.join(' '.join(map(str, d)) if isinstance(d, list) else str(d) for d in dong) + '\n'


# ---------- Đáp án vét cạn ----------
def la_nt(x):
    return x >= 2 and all(x % i for i in range(2, int(x ** 0.5) + 1))


def da_nguyento(a):
    return str(sum(la_nt(x) for x in a))


def da_phanbiet(a):
    kq = [x for i, x in enumerate(a) if x not in a[:i]]
    return f"{len(kq)}\n{' '.join(map(str, kq))}"


def da_daytang(c):
    n = len(c)
    best = (0, 0)   # (độ dài, chỉ số đầu): so sánh tuple → dài hơn, rồi xuất hiện sau
    for i in range(n):
        for j in range(i, n):
            if all(c[t] < c[t + 1] for t in range(i, j)):
                best = max(best, (j - i + 1, i))
    d, i = best
    return f"{d}\n{' '.join(map(str, c[i:i + d]))}"


def da_daycon(k, a):
    # Tách dãy tại các phần tử không chia hết cho k, lấy mảnh dài nhất
    s = ''.join('1' if x % k == 0 else '0' for x in a)
    return str(max(len(m) for m in s.split('0')))


def da_doancon(a):
    n = len(a)
    best, dau = 0, 1
    for i in range(n):
        da = set()
        for j in range(i, n):
            if a[j] in da:
                break
            da.add(a[j])
            if j - i + 1 > best:
                best, dau = j - i + 1, i + 1
    return f'{dau}\n{best}'


def da_doanchia(a):
    n = len(a)
    if n <= 2000:
        # Vét cạn mọi đoạn (i, r)
        dem = 0
        for i in range(n):
            s = 0
            for r in range(i, n):
                s += a[r]
                if s % n == 0:
                    dem += 1
        return str(dem)
    # n lớn: đếm các cặp tổng tiền tố bằng nhau theo modulo n (công thức C(k, 2))
    s, du = 0, [0]
    for x in a:
        s += x
        du.append(s % n)
    return str(sum(k * (k - 1) // 2 for k in Counter(du).values()))


def da_sohoc(n):
    # Đếm ước theo từng cặp (i, n / i)
    dem = sum(1 if i * i == n else 2 for i in range(1, int(n ** 0.5) + 1) if n % i == 0)
    return str(int(dem == 3))


def da_mistake(a, b):
    # Thử mọi cách chép nhầm từng chữ số 5, 6
    def cach(x):
        return [int(''.join(t)) for t in product(*('56' if c in '56' else c for c in str(x)))]
    ca, cb = cach(a), cach(b)
    return f'{min(ca) + min(cb)} {max(ca) + max(cb)}'


def da_bhk(n):
    # Duyệt mọi bội của n không quá 10^9
    return str(next((s for s in range(n, 10 ** 9 + 1, n) if set(str(s)) <= set('720')), 0))


def da_chiaqua(a):
    s = sum(a)
    if s <= 2 * 10 ** 6:
        # Balo trên toàn bộ các tổng: bit w của d bằng 1 nếu chọn được tổng w
        d = 1
        for x in a:
            d |= d << x
        return str(min(abs(s - 2 * w) for w in range(s + 1) if d >> w & 1))
    g = gcd(*a)
    dem = Counter(x // g for x in a)
    if len(dem) <= 2:
        # Nhiều nhất hai loại giá trị: thử mọi số lượng loại 1 (u món) và loại 2 (v món) cho bạn thứ nhất
        (x, p), (y, q) = (list(dem.items()) + [(1, 0)])[:2]
        return str(g * min(abs((2 * u - p) * x + (2 * v - q) * y) for u in range(p + 1) for v in range(q + 1)))
    # Nhiều giá trị khác nhau: chia tham lam rồi đổi chỗ ngẫu nhiên đến khi chênh lệch bằng cận dưới
    # (tổng lẻ thì ít nhất là 1, tổng chẵn thì ít nhất là 0; tính sau khi chia cho ước chung lớn nhất)
    b = [x // g for x in a]
    can = sum(b) % 2
    P, Q = [], []
    for x in sorted(b, reverse=True):
        (P if sum(P) <= sum(Q) else Q).append(x)
    while True:
        lech = sum(P) - sum(Q)
        if abs(lech) == can:
            return str(g * can)
        # Đổi P[i] với Q[j] làm chênh lệch giảm 2(P[i] - Q[j])
        vt = {y: j for j, y in enumerate(Q)}
        for i, x in enumerate(P):
            for dich in (can, -can):
                j = vt.get(x - (lech - dich) // 2)
                if j is not None:
                    break
            if j is not None:
                break
        else:
            i, j = RK.randrange(len(P)), RK.randrange(len(Q))
        P[i], Q[j] = Q[j], P[i]


def da_humberger(bo):
    kq = []
    for s, co, gia, r in bo:
        can = [s.count(c) for c in 'BXP']

        def tien(x):
            return sum(max(0, c * x - d) * g for c, d, g in zip(can, co, gia))
        # Nhảy dần bước 2^k; tien(x) không giảm nên tien(x) <= r < tien(x + 1) chứng tỏ x lớn nhất
        x = 0
        for k in range(41, -1, -1):
            if tien(x + 2 ** k) <= r:
                x += 2 ** k
        assert tien(x) <= r < tien(x + 1)
        if x <= 2000:
            assert x == sum(tien(y) <= r for y in range(1, 2002))
        kq.append(str(x))
    return '\n'.join(kq)


# ---------- Sinh test ----------
def t_nguyento():
    ds = [[2, 4], [7, 13, 27, 13, 29], [1], [2], [1, 1, 1, 4, 6, 8, 9], [999983, 999979, 999981, 1000 * 999 + 1]]
    for n, hi in ((50, 100), (500, 10 ** 4), (999, 10 ** 6 - 1), (999, 10 ** 6 - 1)):
        ds.append([R.randint(1, hi) for _ in range(n)])
    # Test toàn số lớn gần 10^6 (nhiều số nguyên tố, chặn cách thử chia chậm)
    p = [x for x in range(10 ** 6 - 2000, 10 ** 6) if la_nt(x)]
    ds.append([R.choice(p) for _ in range(999)])
    ds.append([R.choice(p + [R.randint(1, 10 ** 6 - 1)]) for _ in range(999)])
    return [(ghep(len(a), a), da_nguyento(a)) for a in ds]


def t_phanbiet():
    ds = [[7, 12, 4, 9, 8, 12, 9, 15], [5], [3, 3, 3, 3], [1, 2, 3, 4, 5], [9999, 1, 9999, 1, 2]]
    for n, hi in ((20, 5), (50, 30), (99, 10), (99, 9999), (99, 60)):
        ds.append([R.randint(1, hi) for _ in range(n)])
    return [(ghep(len(a), a), da_phanbiet(a)) for a in ds]


def t_daytang():
    ds = [[1, 2, 3, 1, 2, 3, 4, 0], [5], [5, 4, 3, 2, 1], [1, 2, 1, 2, 1, 2], [3, 3, 3],
          [-5, -3, 0, 2, 2, 7, 9, 10], [1, 2, 3, 4, 5, 6, 7, 8, 9, 10]]
    for n, hi in ((30, 10), (99, 100), (99, 9999), (99, 3)):
        ds.append([R.randint(-hi, hi) for _ in range(n)])
    # Hai dãy tăng dài bằng nhau: phải lấy dãy sau
    ds.append(list(range(-20, 0)) + [-30] + list(range(-40, -20)) + [-100, -99, -98])
    return [(ghep(len(c), c), da_daytang(c)) for c in ds]


def t_daycon():
    ds = [(6, [6, 14, 6, 24]), (5, [1, 2, 3, 4]), (1, [7, 8, 9]), (3, [3, 6, 9, 12, 15]), (7, [7]),
          (2, [1, 2, 4, 1, 6, 8, 10, 3])]
    for n, k, hi in ((100, 2, 20), (1000, 3, 30), (10 ** 5, 2, 10 ** 9), (10 ** 5, 5, 10 ** 9)):
        ds.append((k, [R.randint(1, hi) for _ in range(n)]))
    # Đoạn dài ~5·10^4 ở giữa; K lớn
    k = 10 ** 9
    a = [R.randint(1, 10 ** 9 - 1) for _ in range(10 ** 5)]
    for i in range(30000, 80000):
        a[i] = 10 ** 9
    ds.append((k, a))
    k = 999
    ds.append((k, [k * R.randint(1, 10 ** 6) if R.random() < 0.97 else R.randint(1, 10 ** 9) for _ in range(10 ** 5)]))
    return [(ghep(f'{len(a)} {k}', a), da_daycon(k, a)) for k, a in ds]


def t_doancon():
    ds = [[5, 2, 4, 1, 5, 3, 2, 7, 6, 9], [1], [4, 4, 4], [1, 2, 3, 4, 5], [1, 2, 1, 2, 3], [3, 1, 2, 3, 2, 1]]
    for n, hi in ((50, 10), (300, 50), (1000, 10 ** 9), (1000, 200), (1000, 30)):
        ds.append([R.randint(1, hi) for _ in range(n)])
    ds.append(list(range(1, 501)) + list(range(1, 501)))
    return [(ghep(len(a), a), da_doancon(a)) for a in ds]


def t_doanchia():
    M = 10 ** 9
    ds = [[3, 1, 4, 1, 5], [2, 4, 1, 3], [7], [-3, 3], [0] * 100,
          [R.randint(-10, 10) for _ in range(100)]]                                     # 50%: n <= 100
    ds += [[R.randint(-M, M) for _ in range(1000)], [R.choice([-M, M]) for _ in range(997)],
           [R.randint(1, 5) for _ in range(1000)]]                                      # 25%: n <= 1000
    n = 10 ** 5
    ds += [[R.randint(-M, M) for _ in range(n)], [n * R.randint(-10 ** 4, 10 ** 4) for _ in range(n)],
           [R.choice([M, -M, 1, -1]) for _ in range(n - 1)]]                            # 25%: n <= 10^5
    # [0..]: n·10^4 chia hết cho n, mọi đoạn đều thỏa mãn – kết quả n(n+1)/2 ≈ 5·10^9 vượt int
    return [(ghep(len(a), a), da_doanchia(a)) for a in ds]


def t_sohoc():
    # 31607 là số nguyên tố lớn nhất có bình phương không quá 10^9
    ds = [25, 1, 4, 12, 36, 0, 999983, 31607 ** 2, 31608 ** 2, 10 ** 9, 31607 * 31601, 173 ** 4]
    return [(ghep(n), da_sohoc(n)) for n in ds]


def t_mistake():
    ds = [(12, 25), (1, 2), (5, 6), (66, 55), (5566, 6655), (123456, 654321), (70809, 1234),
          (565656565, 656565656), (999999999, 999999999), (555555555, 666666666)]
    ds += [tuple(RK.randint(10 ** 8, 10 ** 9 - 1) for _ in range(2)) for _ in range(2)]
    return [(ghep(f'{a} {b}'), da_mistake(a, b)) for a, b in ds]


def t_bhk():
    ds = [3, 1, 2, 7, 11, 720, 2027, 99999, 499999, 500000]
    # Một số N ngẫu nhiên có nghiệm và một số N không có nghiệm
    co = ko = None
    while co is None or ko is None:
        n = RK.randint(10 ** 5, 5 * 10 ** 5)
        if da_bhk(n) == '0':
            ko = n
        else:
            co = n
    return [(ghep(n), da_bhk(n)) for n in ds + [co, ko]]


def t_chiaqua():
    M = 10 ** 5
    ds = [[6, 25, 41, 10, 35, 27, 16], [5, 5], [1, 1000], [3, 3, 2, 2, 2],              # 50%: n <= 100, A <= 1000
          [RK.randint(1, 1000) for _ in range(100)], [1000] * 60 + [999] * 39]
    ds += [[RK.randint(1, M) for _ in range(1000)], [RK.randint(1, M) for _ in range(10 ** 4)],
           [M] * 9999, [RK.randint(M - 5000, M) for _ in range(301)],                   # 50%: n <= 10^4, A <= 10^5
           [7 * RK.randint(1, M // 7) for _ in range(10 ** 4)], [M] * 1001 + [M - 1] * 998]
    for a in ds:
        RK.shuffle(a) if a != ds[0] else None
    return [(ghep(len(a), a), da_chiaqua(a)) for a in ds]


def t_humberger():
    def bo(dai, hi, r):
        return (''.join(RK.choice('BXP') for _ in range(RK.randint(1, dai))), [RK.randint(0, hi) for _ in range(3)],
                [RK.randint(1, hi) for _ in range(3)], RK.randint(1, r))
    G, T = 10 ** 9, 10 ** 12
    ds = [[('BBBXXP', [6, 4, 1], [1, 2, 3], 4), ('BBP', [1, 10, 1], [1, 10, 1], 21)],    # 50%: m, n, k, t <= 1000
          [('B', [0, 0, 0], [1000, 1, 1], 999), ('X', [0, 7, 0], [1, 1, 1], 1), ('P', [5, 5, 0], [1, 1, 2], 10)],
          [bo(5, 10, 100) for _ in range(10)], [bo(100, 1000, 10 ** 5) for _ in range(100)],
          [bo(100, 1000, T) for _ in range(100)],
          [('B', [1000, 0, 0], [1, 1, 1], T), ('BXP' * 33 + 'B', [1000] * 3, [1000] * 3, T)],
          [('B', [G, 0, 0], [1, 1, 1], T), ('BXP', [G] * 3, [1] * 3, T), ('X' * 100, [0, G, 0], [G] * 3, T)],
          [('BXP' * 33 + 'P', [0] * 3, [G] * 3, T), ('BXP' * 33 + 'P', [G] * 3, [G] * 3, T), ('P', [G, G, 0], [1, 1, G], G - 1)],
          [bo(3, G, T) for _ in range(100)], [bo(100, G, T) for _ in range(100)],        # 50%: m, n, k, t <= 10^9
          [bo(10, G, T) for _ in range(1000)], [bo(100, G, T) for _ in range(1000)]]
    return [(ghep(*[d for s, co, gia, r in b for d in (s, co, gia, r)]), da_humberger(b)) for b in ds]


TEST = {'NGUYENTO': t_nguyento, 'PHANBIET': t_phanbiet, 'DAYTANG': t_daytang,
        'DAYCON': t_daycon, 'DOANCON': t_doancon, 'DOANCHIA': t_doanchia,
        'SOHOC': t_sohoc, 'MISTAKE': t_mistake, 'BHK': t_bhk, 'CHIAQUA': t_chiaqua, 'HUMBERGER': t_humberger}


def chay(cmd, inp):
    return subprocess.run(cmd, input=inp, capture_output=True, text=True, timeout=20).stdout.rstrip('\n')


def chuan(s):
    return '\n'.join(' '.join(d.split()) for d in s.strip().split('\n'))


def main():
    os.makedirs(BUILD, exist_ok=True)
    for ma, sinh in TEST.items():
        if len(sys.argv) > 1 and ma not in sys.argv[1:]:
            continue
        exe = os.path.join(BUILD, ma)
        subprocess.run(['g++', '-std=c++17', '-O2', f'-I{INC}', os.path.join(ROOT, ma, f'{ma}.cpp'), '-o', exe], check=True)
        d = os.path.join(ROOT, ma, 'tests')
        os.makedirs(d, exist_ok=True)
        for f in os.listdir(d):
            os.remove(os.path.join(d, f))
        RK.seed(ma)
        ds = sinh()
        for i, (inp, dap) in enumerate(ds, 1):
            c = chuan(chay([exe], inp))
            p = chuan(chay(['python3', os.path.join(ROOT, ma, f'{ma}.py')], inp))
            assert c == p, (ma, i, 'C++ khác Python')
            assert c == chuan(dap), (ma, i, 'sai đáp án vét cạn')
            open(os.path.join(d, f'{i:02d}.inp'), 'w').write(inp)
            open(os.path.join(d, f'{i:02d}.out'), 'w').write(c + '\n')
        print(f'{ma}: {len(ds)} test, C++ và Python khớp nhau và khớp đáp án vét cạn')


if __name__ == '__main__':
    main()
