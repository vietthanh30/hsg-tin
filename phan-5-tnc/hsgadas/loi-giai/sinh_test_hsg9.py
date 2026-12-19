#!/usr/bin/env python3
# Sinh test cho 24 bài trong bai-tap-hsg-9.md: đáp án tính bằng cách độc lập (vét cạn với dữ liệu nhỏ,
# thuật toán khác với dữ liệu lớn) rồi đối chiếu với <MA>.cpp và <MA>.py. Mỗi bài 10 test, chia đúng tỉ lệ ràng buộc.
#   python3 phan-5-tnc/hsgadas/loi-giai/sinh_test_hsg9.py [MA ...]   (không ghi mã: sinh lại tất cả)
import heapq
import os
import random
import string
import subprocess
import sys
import time
from bisect import bisect_right
from collections import Counter
from itertools import accumulate, combinations, groupby

ROOT = os.path.dirname(os.path.abspath(__file__))
INC = os.path.join(ROOT, '..', '..', '..', 'scripts', 'include')
BUILD = os.path.join(ROOT, '..', '..', '..', '.build', 'hsgadas')
R = random.Random()   # đặt lại hạt giống theo mã bài nên sinh riêng từng bài vẫn ra test cũ
E5, E6, E9, E18 = 10 ** 5, 10 ** 6, 10 ** 9, 10 ** 18


def ghep(*dong):
    return '\n'.join(' '.join(map(str, d)) if isinstance(d, (list, tuple)) else str(d) for d in dong) + '\n'


def day(n, lo, hi):
    return [R.randint(lo, hi) for _ in range(n)]


# Mỗi bài: v_<MA>(dữ liệu) -> file vào, d_<MA>(dữ liệu) -> đáp án, t_<MA>() -> danh sách dữ liệu

# ---------- 1. Mảng đánh dấu, đếm tần suất ----------
def v_XHNHIEU(a):
    return ghep(len(a), a)


def d_XHNHIEU(a):
    am, x = min((-len(list(g)), x) for x, g in groupby(sorted(a)))
    return ghep(x, -am)


def t_XHNHIEU():
    return [[9, 7, 6, 9, 6, 5, 8], [4, 8, 9, 3, 15, 5, 6, 10], [5], [-3, -3, 2, 2, -7],
            day(1000, 1, 1000), day(1000, -20, 20),                                    # 60%: N, a <= 10^3
            day(E5, 1, 10 ** 4), day(E5, -100, 100),                                   # 20%: N <= 10^5, a <= 10^4
            day(3 * E5, 1, E9) + [E9] * 3, day(E6, E9 - 3 * E5, E9)]                   # 20%: N <= 10^6, a <= 10^9


def v_DEMKITU(s):
    return ghep(s)


def d_DEMKITU(s):
    return ghep(*[f'{c} {len(list(g))}' for c, g in groupby(sorted(s))])


def t_DEMKITU():
    c = string.ascii_lowercase
    return ['dbakabk', 'a', 'zzzzz', 'zyxcba', c] + [''.join(R.choices(k, k=n)) for k, n in
            ((c, 100), ('xyz', 5000), (c, E5), (c[::2], E6), (c, E6))]


def v_COUNT(a):
    return ghep(len(a), a)


def d_COUNT(a):
    g = [len(list(g)) for _, g in groupby(sorted(a))]
    return ghep(len(g), max(g))


def t_COUNT():
    return [[2, 3, 1, 3, 5, 2, 2, 8], [0], [0, 0, 0], list(range(100)), day(1000, 0, 10 ** 4), day(10 ** 4, 0, 10 ** 4),
            day(10 ** 4, 0, 50),                                                       # 70%: N, A <= 10^4
            day(E5, 0, 10 ** 7), day(3 * E5, 0, E5) + [10 ** 7] * 20, day(E6, 0, 10 ** 7)]


def v_CAPSO(d):
    return ghep((len(d[1]), d[0]), d[1])


def d_CAPSO(d):
    s, a = d
    if len(a) <= 300:
        return ghep(sum(x + y == s for x, y in combinations(a, 2)))
    c = Counter(a)
    return ghep(sum(k * (k - 1) // 2 if 2 * x == s else k * c.get(s - x, 0) if x < s - x else 0 for x, k in c.items()))


def t_CAPSO():
    return [(7, [5, 2, 5, 3, 4, 3, 1, 6, 4, 0]), (5, [5]), (0, [0] * 10), (-4, [-1, -3, -2, -2, 0, -4, 4]), (100, [1, 2, 3]),
            (10, day(300, -20, 30)), (0, day(2000, -500, 500)), (E9, day(E5, 0, E9)),
            (2 * 777, [777] * E5), (-12, day(E5, -1000, 1000))]


def v_SIMILAR(d):
    return ghep(d)


def d_SIMILAR(d):
    l, r = d
    nhom = {}
    for x in range(l, r + 1):
        s = sum(map(int, str(x))) if r <= E5 else TONG[x // 10000] + TONG[x % 10000]
        if s in nhom:
            nhom[s][1] = x
        else:
            nhom[s] = [x, x]
    return ghep(max(y - x for x, y in nhom.values()))


TONG = [sum(map(int, str(x))) for x in range(10001)]


def t_SIMILAR():
    return [(10, 30), (7, 7), (0, 9), (95, 105), (1, 1000),                            # 50%: l, r <= 10^3
            (12345, 98765), (999500, 1002500), (0, 10 ** 7), (1234567, 9876543), (9999000, 10 ** 7)]


def v_UCLNMAX(a):
    return ghep(len(a), a)


def d_UCLNMAX(a):
    from math import gcd
    if len(a) <= 300:
        return ghep(max(gcd(x, y) for x, y in combinations(a, 2)))
    # Phân tích từng số ra các ước, d lớn nhất là ước của ít nhất hai số
    da, kq = set(), 1
    for x in sorted(a, reverse=True):
        i = 1
        while i * i <= x:
            if x % i == 0:
                for u in (i, x // i):
                    if u in da:
                        kq = max(kq, u)
                    else:
                        da.add(u)
            i += 1
    return ghep(kq)


def t_UCLNMAX():
    nt = [p for p in range(2, 30000) if all(p % i for i in range(2, int(p ** 0.5) + 1))]
    return [[12, 5, 6, 4, 7, 10], [1, 1], [E6, E6], [2, 3, 5, 7, 11], day(300, 1, 1000), day(300, 1, E6), R.sample(nt, 2000),
            day(5000, 1, E6), R.sample(nt, 3000) + [499979, 999958], None]


# ---------- 2. Mảng cộng dồn ----------
def v_BOSOI(d):
    return ghep(d)


def d_BOSOI(d):
    n, k, m = d
    a = [0] * n
    for _ in range(k):
        for i in range(n):
            a[i] += 1 if i < 2 else sum(a[:i])
    return ghep(a[m - 1])


def t_BOSOI():
    return [(4, 1, 3), (5, 2, 4), (5, 3, 4), (1, 1, 1), (2, 30, 2), (30, 1, 30), (10, 10, 10), (20, 15, 17), (30, 30, 29),
            (30, 30, 30)]


def v_YEUTHICH(a):
    return ghep(len(a), a)


def d_YEUTHICH(a):
    if len(a) <= 300:
        return ghep(max(sum(a[i:j]) for i in range(len(a)) for j in range(i + 1, len(a) + 1)))
    kq = t = a[0]
    for x in a[1:]:
        t = max(t + x, x)
        kq = max(kq, t)
    return ghep(kq)


def t_YEUTHICH():
    return [[2, -5, 4, -2, 3], [-7], [-3, -1, -5, -2], [1, 2, 3, 4], day(300, -100, 100),        # 50%: n <= 500
            day(1000, -E9, E9), day(5000, -1000, 1000), [-E9] * 2500 + [5] * 2500,               # 30%: n <= 5000
            day(2 * E5, -E9, E9), [E9] * (2 * E5)]                                               # 20%: n <= 2.10^5


def v_CHUMDEN(d):
    return ghep((len(d[1]), d[0]), d[1])


def d_CHUMDEN(d):
    k, a = d
    n = len(a)
    if n <= 100:
        return ghep(sum(sum(x % 2 for x in a[i:j]) == k for i in range(n) for j in range(i + 1, n + 1)))
    # Chọn k số lẻ liên tiếp: nhân số cách kéo dài sang trái với số cách kéo dài sang phải
    vt = [-1] + [i for i in range(n) if a[i] % 2] + [n]
    return ghep(sum((vt[i] - vt[i - 1]) * (vt[i + k] - vt[i + k - 1]) for i in range(1, len(vt) - k)))


def t_CHUMDEN():
    return [(2, [1, 3, 2, 3]), (1, [2, 4, 6]), (10, day(100, 1, E6)),                            # 30%: n <= 100
            (3, day(1000, 1, 100)), (50, day(5000, 1, E6)), (1, [2] * 2500 + [1] + [2] * 2499),  # 30%: n <= 5000
            (100, day(E5, 1, E6)), (1, [2] * 250000 + [7] + [4] * 250000), (E5, [1] * 3 * E5), (777, day(E6, 1, E6))]


def v_TONGKHONG(a):
    return ghep(len(a), a)


def d_TONGKHONG(a):
    if len(a) <= 300:
        return ghep(sum(sum(a[i:j]) == 0 for i in range(len(a)) for j in range(i + 1, len(a) + 1)))
    return ghep(sum(k * (k - 1) // 2 for k in Counter(accumulate(a, initial=0)).values()))


def t_TONGKHONG():
    return [[3, 4, -7, 3], [0], [5], [0] * 20, [1, -1] * 50, day(300, -5, 5), day(5000, -100, 100), day(99999, -E9, E9),
            [0] * 99999, [R.choice((-E9, E9)) for _ in range(99998)]]


# ---------- 3. Mảng hiệu ----------
def v_HANGCAY(d):
    return ghep((d[0], len(d[1])), *d[1])


def d_HANGCAY(d):
    n, voi = d
    return ghep(sum(any(abs(j - x) <= r for x, r in voi) for j in range(1, n + 1)))


def t_HANGCAY():
    def voi(n, m, hi):
        return n, [(x, R.randint(1, hi)) for x in sorted(R.sample(range(1, n + 1), m))]
    return [(8, [(2, 2), (5, 1)]), (200, [(150, 100)]), (2, [(1, 1)]),                           # 30%: m = 1
            (50, [(5, 3), (15, 4), (30, 10)]), (200, [(x, 4) for x in range(5, 200, 11)]), (200, [(1, 99), (200, 99)]),
            voi(2000, 8, 100), voi(2000, 300, 3), voi(1999, 1999, 100), voi(2000, 15, 60)]


VET_DAYSO = '''#include <cstdio>
#include <vector>
int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    std::vector<long long> a(n);
    for (auto &x : a) scanf("%lld", &x);
    while (q--) {
        int t, l, r; long long x, s = 0;
        scanf("%d %d %d", &t, &l, &r);
        if (t == 1) { scanf("%lld", &x); for (int i = l - 1; i < r; i++) a[i] += x; }
        else { for (int i = l - 1; i < r; i++) s += a[i]; printf("%lld\\n", s); }
    }
}
'''


def v_DAYSO(d):
    return ghep((len(d[0]), len(d[1])), d[0], *d[1])


def d_DAYSO(d):
    # Làm trực tiếp trên mảng (C++ cho nhanh)
    exe = os.path.join(BUILD, 'vet_dayso')
    if not os.path.exists(exe):
        with open(exe + '.cpp', 'w') as f:
            f.write(VET_DAYSO)
        subprocess.run(['g++', '-std=c++17', '-O3', exe + '.cpp', '-o', exe], check=True)
    return subprocess.run([exe], input=v_DAYSO(d), capture_output=True, text=True, check=True).stdout


def t_DAYSO():
    def bo(n, q, A, X, loai=(1, 2)):
        ds = []
        for i in range(q):
            l, r = sorted(day(2, 1, n))
            ds.append((1, l, r, R.randint(1, X)) if i < q - 1 and R.choice(loai) == 1 else (2, l, r))
        return day(n, 1, A), ds
    M = 10 ** 12
    return [([5, 6, 9, 1, 2, 1, 10, 15], [(1, 4, 7, 15), (2, 3, 8), (1, 2, 5, 17), (2, 1, 6)]), ([7], [(2, 1, 1)]),
            ([1, 1], [(1, 1, 2, E9), (1, 2, 2, 5), (2, 1, 1), (2, 2, 2), (2, 1, 2)]), bo(10, 20, 10, 10), bo(100, 100, 1000, 1000),
            bo(1000, 1000, M, E9), bo(2000, 2000, M, E9), bo(E5, E5, M, E9, (2,)), bo(E5, E5, M, E9), bo(E5, E5, M, E9, (1, 1, 1, 2))]


# ---------- 4. Cửa sổ trượt ----------
def v_BOMAX(a):
    return ghep(len(a), a)


def d_BOMAX(a):
    am, i = min((-sum(a[i:i + 3]), i) for i in range(len(a) - 2))
    return ghep(-am, (i + 1, i + 3))


def t_BOMAX():
    return [[2, 8, 4, 6, 3], [6, 3, 7, 4], [-5, -5, -5, -5],                                     # 30%: N <= 50
            day(3, -E18, E18), [E18] * 1000, [-E18] * 1000 + [-E18 + 1], day(5000, -10, 10), day(E5, -E18, E18),
            day(E5, 1, E18), sorted(day(E5, -E18, E18))]


def v_KHOBAU(d):
    return ghep((len(d[1]), d[0]), d[1])


def d_KHOBAU(d):
    k, h = d
    if len(h) <= 2000:
        am, t = min((-sum(t <= x <= t + k for x in h), t) for t in set(h))
    else:
        b = sorted(h)
        am, t = min((i - bisect_right(b, x + k), x) for i, x in enumerate(b))
    kq = [x for x in h if t <= x <= t + k]
    assert len(kq) == -am >= 2
    return ghep(-am, kq)


def t_KHOBAU():
    return [(11, [10, 5, 90, 6, 20, 9, 16, 100]), (1, [5, 5]), (3, [1, 9, 4, 12]), (E9, day(50, 1, E9)), (10, day(100, 1, 200)),
            (1, day(1000, 1, 300)), (10 ** 6, day(2000, 1, E9)), (10 ** 7, day(20000, 1, E9)), (100, day(20000, 1, 10 ** 4)),
            (5 * 10 ** 8, day(20000, 1, E9))]


def v_DONU(d):
    return ghep((len(d[1]), d[0]), d[1])


def d_DONU(d):
    k, s = d
    n = len(s)
    if n <= 300:
        return ghep(max(max(map(len, (s[:i] + '1' * k + s[i + k:]).split('0'))) for i in range(n - k + 1)))
    # Vị trí số 0 gần nhất bên trái, bên phải đoạn được đổi (tìm nhị phân)
    vt = [-1] + [i for i in range(n) if s[i] == '0'] + [n]
    kq = 0
    for i in range(n - k + 1):
        kq = max(kq, vt[bisect_right(vt, i + k - 1)] - vt[bisect_right(vt, i - 1) - 1] - 1)
    return ghep(kq)


def t_DONU():
    def xau(n, p):
        return ''.join('1' if R.random() < p else '0' for _ in range(n))
    return [(2, '0101110000101'), (3, '100001'), (1, '01'),                                      # 30%: n <= 100
            (1, '1' * 300 + '0' * 500), (20, xau(1000, 0.8)), (999, xau(1000, 0.5)),             # 30%: n <= 1000
            (5, xau(E5, 0.9)), (1, '1' * 499999 + '0' + '1' * 500000), (300, xau(E6, 0.99)), (E6, '0' * E6)]


# ---------- 5. Sắp xếp ----------
def v_SOANHCA(s):
    return ghep(s)


def d_SOANHCA(s):
    s = str(s)
    return ghep(''.join(c * s.count(c) for c in '9876543210'))


def t_SOANHCA():
    def so(n):
        return R.choice('123456789') + ''.join(R.choices('0123456789', k=n - 1))
    return [216, 10201, 5, 100, 250, 99, 2 ** 50, so(15), so(251), so(1000)]


def v_TINHTONG(d):
    return ghep((len(d[1]), d[0]), d[1])


def d_TINHTONG(d):
    return ghep(sum(heapq.nlargest(*d)))


def t_TINHTONG():
    return [(2, [3, 9, 4, 1]), (2, [5, 5]), (2, day(10, 1, 100)), (2, day(10, 1, E9)),           # 40%: K = 2, n <= 10
            (3, list(range(1, 11))), (3, day(50, 1, 1000)), (3, day(100, 1, E9)),                # 30%: K = 3, n <= 100
            (500, day(1000, 1, E9)), (77777, day(E5, 1, E9)), (E5, [E9] * E5)]


def v_NHAC(a):
    return ghep(len(a), a)


def d_NHAC(a):
    # Chọn dần bài ngắn nhất (mã số nhỏ nhất) còn lại bằng hàng đợi ưu tiên
    q = [(x, i) for i, x in enumerate(a, 1)]
    heapq.heapify(q)
    d, kq, tong = 0, [], 0
    while q:
        x, i = heapq.heappop(q)
        d += x
        tong += d
        kq.append((i, d))
    return ghep(*kq, tong)


def t_NHAC():
    return [[8, 3, 4], [5], [4, 4, 4, 4], [1, 2, 3, 4, 5], [9, 7, 5, 3, 1], day(20, 1, 10), day(1000, 1, 60), day(1000, 1, 10 ** 4),
            day(E5, 1, 10 ** 4), [10 ** 4] * E5]


def v_MAXPRO(d):
    return ghep(d)


def d_MAXPRO(d):
    *x, m = d
    return ghep(max(p * q for p, q in combinations(x, 2)) % m)


def t_MAXPRO():
    return [(3, 2, 5, 4), (2, -3, -2, 100), (0, -5, 7, 10), (-1, -1, 1, 1), (E9, E9, -E9, E9 - 1), (*day(3, -E9, E9), 999999937),
            (*day(3, -E9, -1), R.randint(1, E9)),                                                # 70%: <= 10^9
            (E18, E18 - 1, E18 - 3, E18 - 11), (-E18, -E18 + 7, E18, 999999999999999989), (*day(3, -E18, E18), R.randint(E9, E18))]


def v_SHOES(d):
    return ghep((len(d[1]), d[0]), d[1])


def d_SHOES(d):
    k, s = d
    if len(s) <= 10:
        def thu(a):
            if len(a) < 2:
                return 0
            return max([thu(a[1:])] + [1 + thu(a[1:i] + a[i + 1:]) for i in range(1, len(a)) if abs(a[0] - a[i]) <= k])
        return ghep(thu(s))
    if k == 0:
        return ghep(sum(v // 2 for v in Counter(s).values()))
    # Mỗi cụm liên tiếp có khoảng cách kề nhau <= k (sau sắp xếp) dài m thì ghép được m // 2 đôi
    b = sorted(s)
    cum = [1]
    for x, y in zip(b, b[1:]):
        if y - x <= k:
            cum[-1] += 1
        else:
            cum.append(1)
    return ghep(sum(m // 2 for m in cum))


def t_SHOES():
    return [(0, [3, 1, 5, 1, 1, 1]), (0, [4]), (0, day(1000, 0, 100)), (0, day(2 * E5, 0, E5)), (0, [7] * 199999),   # 50%: d = 0
            (2, [3, 1, 2, 4, 1, 1]), (10, day(10, 0, 60)), (300, day(1000, 0, E6)),                                # 30%: n <= 1000
            (1, day(2 * E5, 0, E6)), (3, day(2 * E5 - 1, 0, E6))]


# ---------- 6. Tìm kiếm nhị phân ----------
def v_PHILAO(d):
    return ghep((len(d[1]), d[0]), d[1])


def d_PHILAO(d):
    m, a = d
    b = sorted(a)
    s = [0] + list(accumulate(b))

    def go(h):
        i = bisect_right(b, h)
        return s[-1] - s[i] - (len(b) - i) * h
    if b[-1] <= 1000:
        h = max((h for h in range(b[-1] + 1) if sum(max(0, x - h) for x in a) >= m), default=-1)
    else:
        h = -1
        for k in range(30, -1, -1):
            if go(h + 2 ** k) >= m:
                h += 2 ** k
    return ghep(go(b[0]), h)


def t_PHILAO():
    return [(7, [20, 15, 10, 18]), (10, [3, 3, 3]), (9, [3, 3, 3]), (1, [1]), (500, day(100, 1, 1000)), (10 ** 7, day(10 ** 4, 1, E9)),
            (10 ** 7, day(10 ** 4, 1, 900)),                                                     # 70%: n <= 10^4
            (10 ** 7, [E9] * E5), (9999999, day(3 * E5, 1, 1000)), (R.randint(1, 10 ** 7), day(E6, 1, E9))]


def v_TRAMPS(d):
    return ghep(len(d[0]), *d[0], d[1])


def d_TRAMPS(d):
    a, k = d
    C = E6
    n = len(a)
    b = sorted(x % C for x in a)
    c = b + [x + C for x in b]
    # Đáp án chỉ có thể là một nửa (làm tròn lên) độ dài một cung nối hai trạm thu
    uv = sorted({(c[j] - c[i] + 1) // 2 for i in range(n) for j in range(i, i + n)})

    def ok(r):
        for i in range(n):
            j = i
            for _ in range(k):
                j = bisect_right(c, c[j] + 2 * r)
                if j >= i + n:
                    return True
        return False
    lo, hi = 0, len(uv) - 1
    while lo < hi:
        g = (lo + hi) // 2
        if ok(uv[g]):
            hi = g
        else:
            lo = g + 1
    return ghep(uv[lo])


def t_TRAMPS():
    def vt(n, hi=E6 - 1):
        return R.sample(range(hi + 1), n)
    return [([5, 1000, 12345, 987], 2), ([1, 999999], 1), ([0], 1), ([0, 250000, 500000, 750000], 1), (vt(10), 10), (vt(20), 3),
            (vt(100), 7), (vt(1000), 1), (vt(1000), 30), (vt(1000), 400)]


# ---------- 7. Hai con trỏ ----------
def v_TB(a):
    return ghep(len(a), a)


def d_TB(a):
    if len(a) <= 100:
        return ghep(sum(x + z == 2 * y for x, y, z in combinations(sorted(a), 3)))
    co = set(a)
    dem = 0
    for nhom in ([x for x in a if x % 2 == 0], [x for x in a if x % 2]):
        for i, x in enumerate(nhom):
            dem += sum((x + y) // 2 in co for y in nhom[:i])
    return ghep(dem)


def t_TB():
    def ds(n, m):
        return R.sample(range(-m, m + 1), n)
    return [[2, 3, 1, 5, 6], [1, 2, 4], [-1, 0, 1], [-10, 10, 0, 5, -5], ds(100, 60), ds(1000, 1000), ds(1000, E6), ds(10 ** 4, E6),
            ds(10 ** 4, 5000)[:10 ** 4], [2 * x for x in ds(10 ** 4, E6 // 2)]]


def v_XAUDX(s):
    return ghep(s)


def d_XAUDX(s):
    n = len(s)
    if n <= 100:
        return ghep(max(j - i for i in range(n) for j in range(i + 1, n + 1) if s[i:j] == s[i:j][::-1]))
    # Thử độ dài: có xâu đối xứng dài L thì có xâu dài L - 2, tìm riêng L chẵn và L lẻ
    kq = 1
    for le in (0, 1):
        L = 2 + le
        while L <= n and any(s[i:i + L] == s[i:i + L][::-1] for i in range(n - L + 1)):
            kq = max(kq, L)
            L += 2
    return ghep(kq)


def t_XAUDX():
    c = string.ascii_letters + string.digits

    def x(k, n):
        return ''.join(R.choices(k, k=n))
    g = x(c, 700)
    return ['ABFGHIKLMLKIHGH', 'a', 'aA', 'abba', x('ab', 100), x('01', 254),                    # 60%: N < 255
            x(c, 500) + g + g[::-1] + x(c, 100), 'A' * 2000, x('ab', 2000), 'a' * 999 + 'b' + 'a' * 1000]


MA = [k[2:] for k in list(globals()) if k.startswith('t_')]


def lay(ma, loai):
    return globals()[f'{loai}_{ma}']


def bien_dich(ma):
    os.makedirs(BUILD, exist_ok=True)
    exe = os.path.join(BUILD, ma)
    subprocess.run(['g++', '-std=c++17', '-O2', '-Wall', f'-I{INC}', os.path.join(ROOT, ma, f'{ma}.cpp'), '-o', exe], check=True)
    return exe, os.path.join(ROOT, ma, f'{ma}.py')


def chay(cmd, inp):
    t = time.time()
    kq = subprocess.run(cmd, input=inp, capture_output=True, text=True, timeout=30, check=True).stdout
    return '\n'.join(' '.join(d.split()) for d in kq.strip().split('\n')) + '\n', time.time() - t


def main():
    for ma in MA:
        if len(sys.argv) > 1 and ma not in sys.argv[1:]:
            continue
        exe, py = bien_dich(ma)
        R.seed(ma)
        ds = lay(ma, 't')()
        if ma == 'UCLNMAX':
            # Test lớn nhất: 2.10^5 số, biết trước đáp án (ước lớn nhất được cài vào)
            ds[-1] = day(2 * E5 - 2, 1, E5) + [499999, 999998]
        assert len(ds) == 10
        d = os.path.join(ROOT, ma, 'tests')
        os.makedirs(d, exist_ok=True)
        tc = tp = 0
        for i, x in enumerate(ds, 1):
            inp = lay(ma, 'v')(x)
            dap = ghep(499999) if ma == 'UCLNMAX' and i == 10 else lay(ma, 'd')(x)
            c, t1 = chay([exe], inp)
            p, t2 = chay([sys.executable, py], inp)
            assert c == p, (ma, i, 'C++ khác Python')
            assert c == dap, (ma, i, 'sai đáp án độc lập')
            tc, tp = max(tc, t1), max(tp, t2)
            with open(os.path.join(d, f'{i:02d}.inp'), 'w') as f:
                f.write(inp)
            with open(os.path.join(d, f'{i:02d}.out'), 'w') as f:
                f.write(dap)
        print(f'{ma}: {len(ds)} test khớp, lâu nhất C++ {tc:.2f}s, Python {tp:.2f}s', flush=True)


if __name__ == '__main__':
    main()
