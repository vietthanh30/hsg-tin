#!/usr/bin/env python3
# Sinh bộ test cho các bài Phần 2 (Cẩm nang thuật toán).
#   python3 phan-2-thuat-toan/loi-giai/sinh_test.py            -> sinh tất cả
#   python3 phan-2-thuat-toan/loi-giai/sinh_test.py DOANLT TH  -> sinh vài bài
# Mỗi bài 10 test: các test đầu là ví dụ trong đề (vi-du.txt), còn lại sinh ngẫu nhiên – nhỏ trước (subtask),
# lớn sau (sát giới hạn đề; vài bài giới hạn 10^6 dòng được giảm còn ~2-3·10^5 cho gọn).
# Output sinh bằng lời giải mẫu <MA>.cpp (hoặc <MA>.py với bài ghi trong DUNG_PY), seed cố định nên chạy lại ra y hệt.
import os
import random
import string
import subprocess
import sys

ROOT = os.path.dirname(os.path.abspath(__file__))
BUILD = os.path.join(ROOT, '..', '..', '.build', 'phan2')
INC = os.path.join(ROOT, '..', '..', 'scripts', 'include')
SO_TEST = 10
DUNG_PY = set()                 # bài sinh output bằng <MA>.py thay vì <MA>.cpp

R = random.Random()


def ri(a, b):
    return R.randint(a, b)


def day(n, a, b):
    return ' '.join(str(ri(a, b)) for _ in range(n))


def so_lon(nd):                 # số tự nhiên nd chữ số, không có số 0 đầu
    return str(ri(1, 9)) + ''.join(R.choice(string.digits) for _ in range(nd - 1))


def chu(n, bang=string.ascii_lowercase):
    return ''.join(R.choice(bang) for _ in range(n))


def ten_nguoi():
    ho = ['Nguyen', 'Tran', 'Le', 'Pham', 'Hoang', 'Vu', 'Dang', 'Bui', 'Do', 'Ngo']
    dem = ['Van', 'Thi', 'Minh', 'Duc', 'Thu', 'Hoang', 'Ngoc', 'Quang']
    ten = ['An', 'Binh', 'Cuong', 'Dung', 'Hai', 'Lan', 'Minh', 'Nam', 'Phong', 'Quan', 'Son', 'Trang']
    return f'{R.choice(ho)} {R.choice(dem)} {R.choice(ten)}'


# ---------------------------------------------------------------- bộ sinh: g(t) với t = 0..1 (nhỏ -> lớn)
def lon(t):                     # True với các test lớn
    return t >= 0.5


def co(t, nho, vua, max_):      # cỡ dữ liệu: nhỏ (t < 0.5), vừa, và sát giới hạn chỉ ở test cuối (t >= 0.9)
    return nho if t < 0.5 else (vua if t < 0.9 else max_)


G = {}


def gen(*names):
    def deco(f):
        for n in names:
            G[n] = f
        return f
    return deco


@gen('FDTHCN')
def _(t):
    hi = 10 ** 9 if lon(t) else 1000
    return f'{ri(1, hi)} {ri(1, hi)}\n'


@gen('CBXAUMAX')
def _(t):
    n = ri(2, 1000 if lon(t) else 20)
    bang = string.ascii_letters + string.digits + '.'
    co_cach = t > 0.25
    xs = []
    for _ in range(n):
        s = chu(ri(1, 30), bang)
        if co_cach:
            s = ' '.join(chu(ri(1, 8), bang) for _ in range(ri(1, 4)))
        xs.append(s)
    # xâu dài nhất phải duy nhất
    i = ri(0, n - 1)
    xs[i] = (' '.join(chu(ri(5, 9), bang) for _ in range(5)) if co_cach else chu(45, bang))
    return f'{n}\n' + '\n'.join(xs) + '\n'


@gen('TONGDSN')
def _(t):
    n = ri(1, 10 ** 5 if lon(t) else 100)
    return '\n'.join(str(ri(-1000, 1000)) for _ in range(n)) + '\n'


@gen('TONGSN')
def _(t):
    n = 10 ** 5 if lon(t) else ri(1, 50)
    s, tong = [], 0
    while len(s) < n:
        if R.random() < 0.5:
            s.append(chu(ri(1, 5)))
        else:
            d = ri(1, 15 if R.random() < 0.002 or not lon(t) else 6)
            x = so_lon(d) if R.random() < 0.9 else '0' * d
            if tong + int(x) > 9 * 10 ** 18:
                continue
            tong += int(x)
            s.append(x)
            s.append(chu(1))
    return ''.join(s)[:n].rstrip(string.digits) + 'z\n'


@gen('FINDDIGIT')
def _(t):
    return f'{ri(0, 10 ** 9 if lon(t) else 1000)}\n{ri(1, 10 ** 9 if lon(t) else 10 ** 4)}\n'


@gen('SO')
def _(t):
    nd = ri(1, 1000 if lon(t) else 18)
    a = so_lon(nd)
    k = ri(0, 3)
    if k == 0:
        b = a
    elif k == 1:                # khác ở một chữ số giữa
        i = ri(0, nd - 1)
        b = a[:i] + str((int(a[i]) + ri(1, 9)) % 10 if i else ri(1, 9)) + a[i + 1:]
    else:
        b = so_lon(ri(1, 1000 if lon(t) else 18))
    return f'{a}\n{b}\n'


@gen('CONGSLN')
def _(t):
    nd = 1000 if lon(t) else 16
    return f'{so_lon(ri(1, nd))}\n{so_lon(ri(1, nd))}\n'


@gen('NHAN')
def _(t):
    return f'{so_lon(ri(1, 1000) if lon(t) else ri(1, 9))}\n{ri(1, 10 ** 9)}\n'


@gen('CONGNHAN')
def _(t):
    nd = 1000 if lon(t) else 20
    return f'{so_lon(ri(1, nd))}\n{so_lon(ri(1, nd))}\n'


@gen('CACHDEU')
def _(t):
    hi = 10 ** 9 if lon(t) else 1000
    a, b = sorted((ri(1, hi), ri(1, hi)))
    return f'{a}\n{b}\n{ri(1, hi if R.random() < 0.5 else 50)}\n'


@gen('TODASO')
def _(t):
    return f'{ri(1, 10 ** 8 if lon(t) else 1000)}\n'


@gen('DEMBOI1')
def _(t):
    T = co(t, ri(1, 100), ri(1, 10 ** 4), 10 ** 5)
    hi = 10 ** 18 if lon(t) else 10 ** 6
    rows = []
    for _ in range(T):
        n = ri(1, hi)
        rows.append(f'{n} {ri(1, n)}')
    return f'{T}\n' + '\n'.join(rows) + '\n'


@gen('CHIAHET2')
def _(t):
    if t < 0.4:
        a, b = sorted((ri(1, 32000), ri(1, 32000)))
        k = ri(1, 32000)
    elif t < 0.8:
        a = ri(1, 10 ** 9 - 10 ** 6)
        b = a + ri(0, 10 ** 6)
        k = ri(1, 10 ** 9)
    else:
        a, b = sorted((ri(1, 10 ** 18), ri(1, 10 ** 18)))
        k = ri(1, 10 ** R.choice([3, 9, 18]))
    return f'{k}\n{a}\n{b}\n'


@gen('DEMBOI')
def _(t):
    T = ri(1, 100)
    return f'{T}\n' + '\n'.join(str(ri(1, 10 ** 10 if lon(t) else 1000)) for _ in range(T)) + '\n'


@gen('CSCC')
def _(t):
    return f'{ri(0, 10 ** 9) if lon(t) else ri(0, 6)}\n'


@gen('DEMCS2')
def _(t):
    return f'{ri(1, 10 ** 12 if lon(t) else 10 ** 6)}\n'


@gen('TIMSO2')
def _(t):
    return f'{ri(1, 10 ** 9 if lon(t) else 100)}\n'


@gen('TONGHV')
def _(t):
    nd = ri(1, 10 if lon(t) else 5)
    ds = R.sample(string.digits, nd)
    if ds[0] == '0':
        ds[0], ds[-1] = ds[-1], ds[0]
    if ds[0] == '0':
        ds[0] = '7'
    return ''.join(ds) + '\n'


@gen('XEPHINH')
def _(t):
    return f'{ri(0, 10 ** 9 if lon(t) else 1000)}\n'


@gen('XDX')
def _(t):
    return f'{ri(1, 10 ** 10 if lon(t) else 10 ** 4)}\n'


@gen('SONN2')
def _(t):
    n = co(t, ri(1, 50), ri(1, 2 * 10 ** 4), 10 ** 5)
    lo, hi = [(0, 3), (0, 10 ** 6), (-10 ** 6, 10 ** 6), (-10 ** 18, 10 ** 18)][min(3, int(t * 4))]
    a = [ri(lo, hi) for _ in range(n)]
    if lon(t) and hi - lo > 100:
        a = [x for x in a for _ in range(ri(1, 2))][:n]   # nhiều số lặp
    R.shuffle(a)
    return f'{len(a)}\n{" ".join(map(str, a))}\n'


@gen('CHUCAI')
def _(t):
    return chu(ri(1, 255 if lon(t) else 30), string.ascii_letters + string.digits) + '\n'


@gen('DAYCON1034', 'DAYVONG')
def _(t):
    n = co(t, ri(1, 1000), ri(1, 2 * 10 ** 4), 10 ** 5)
    k = ri(1, min(n, 10 ** 4))
    return f'{n} {k}\n{day(n, -10 ** 9, 10 ** 9)}\n'


@gen('TH')
def _(t):
    n, q = co(t, (ri(1, 1000), ri(1, 1000)), (ri(1, 2 * 10 ** 4), ri(1, 2 * 10 ** 4)), (10 ** 5, 10 ** 5))
    qs = '\n'.join(f'{R.choice("TH")} {ri(1, n)}' for _ in range(q))
    return f'{n} {q}\n{day(n, -10 ** 9, 10 ** 9)}\n{qs}\n'


@gen('DOANLT')
def _(t):
    n, m = co(t, (ri(1, 1000), ri(1, 1000)), (ri(1, 2 * 10 ** 4), ri(1, 2 * 10 ** 4)), (2 * 10 ** 5, 2 * 10 ** 5))
    qs = []
    for _ in range(m):
        x, y = sorted((ri(1, n), ri(1, n)))
        qs.append(f'{x} {y}')
    return f'{n}\n{day(n, -999, 999)}\n{m}\n' + '\n'.join(qs) + '\n'


def doan(n):
    x, y = sorted((ri(1, n), ri(1, n)))
    return f'{x} {y}'


@gen('TANGDOAN')
def _(t):
    n, p, q = co(t, (ri(1, 1000), ri(1, 1000), ri(1, 1000)), (2 * 10 ** 4, ri(1, 2 * 10 ** 4), ri(1, 2 * 10 ** 4)), (10 ** 5, 10 ** 5, 10 ** 5))
    return (f'{n}\n{day(n, -10 ** 6, 10 ** 6)}\n{p}\n' + '\n'.join(doan(n) for _ in range(p)) +
            f'\n{q}\n' + '\n'.join(doan(n) for _ in range(q)) + '\n')


def bang_con(m, n):
    a1, a2 = sorted((ri(1, m), ri(1, m)))
    b1, b2 = sorted((ri(1, n), ri(1, n)))
    return f'{a1} {b1} {a2} {b2}'


@gen('TONGBANGCON')
def _(t):
    m, n, k = co(t, (ri(1, 50), ri(1, 50), ri(1, 500)), (ri(100, 200), ri(100, 200), 10 ** 4), (500, 500, 5 * 10 ** 4))
    hi = 10 ** 12 if t > 0.7 else 100
    rows = '\n'.join(day(n, 0, hi) for _ in range(m))
    return f'{m} {n}\n{rows}\n{k}\n' + '\n'.join(bang_con(m, n) for _ in range(k)) + '\n'


@gen('TANGBANG')
def _(t):
    m, n, q = (ri(500, 1000), ri(500, 1000), 1000) if lon(t) else (ri(1, 100), ri(1, 100), ri(1, 100))
    return f'{m} {n} {q}\n' + '\n'.join(bang_con(m, n) for _ in range(q)) + '\n'


@gen('BHTHOI')
def _(t):
    n = co(t, ri(3, 30), ri(100, 150), 500)
    m = co(t, ri(1, 100), 10 ** 4, 5 * 10 ** 4)
    rows = '\n'.join(day(n, -10 ** 9, 10 ** 9) for _ in range(n))
    qs = []
    for _ in range(m):
        k = ri(1, (n - 1) // 2 if lon(t) else min(100, (n - 1) // 2))
        qs.append(f'{ri(k + 1, n - k)} {ri(k + 1, n - k)} {k}')
    return f'{n}\n{rows}\n{m}\n' + '\n'.join(qs) + '\n'


@gen('CPHUONG')
def _(t):
    hi = 10 ** 18 if lon(t) else 10 ** 9
    x = ri(0, int(hi ** 0.5))
    n = x * x + R.choice([0, 0, 1, -1, 2 * x]) if x else R.choice([0, 1, 2])
    return f'{max(0, min(n, hi))}\n'


@gen('DSCP')
def _(t):
    hi = 10 ** 18 if lon(t) else 10 ** 8
    x = ri(1, int(hi ** 0.5))
    return f'{max(1, min(hi, x * x + R.choice([0, -1, 1, ri(0, 2 * x)])))}\n'


@gen('KCHUSO')
def _(t):
    hi = 10 ** 6 if lon(t) else 10
    m, n = ri(0, hi), ri(0, hi)
    if m == 0 and n == 0:
        n = 1
    return f'{m} {n} {ri(1, 9)}\n'


@gen('TIMUOC')
def _(t):
    if lon(t):
        n = R.choice([ri(1, 10 ** 12), 963761198400, 735134400 * 1000, 999999999989, 999966000289])
    else:
        n = ri(1, 10 ** 6)
    return f'{n}\n'


@gen('UCLN')
def _(t):
    hi = 10 ** 18 if lon(t) else 10 ** 9
    g = ri(1, 10 ** 6)
    return f'{ri(1, hi // g) * g} {ri(1, hi // g) * g}\n'


@gen('BCNN')
def _(t):
    g = ri(1, 1000)
    return f'{ri(1, 10 ** 9 // g) * g} {ri(1, 10 ** 9 // g) * g}\n'


@gen('KTNT')
def _(t):
    if lon(t):
        n = R.choice([ri(1, 10 ** 12), 999999999989, 1000000007 * 999983, 999983 * 999983, 1000003])
    else:
        n = ri(1, 10 ** 6)
    return f'{n}\n'


@gen('PNUMBER')
def _(t):
    hi = 2 * 10 ** 6 if lon(t) else 10 ** 5
    a, b = sorted((ri(1, hi), ri(1, hi)))
    return f'{a} {b}\n'


@gen('TONGSLUOC')
def _(t):
    n = co(t, ri(1, 1000), ri(1, 3 * 10 ** 4), 3 * 10 ** 5)
    return f'{n}\n{day(n, 1, 10 ** 6)}\n'


@gen('TSNT')
def _(t):
    if lon(t):
        n = R.choice([ri(2, 10 ** 14), 99999999999973, 9999991 * 9999991, 2 ** 46, 3 ** 29, 10 ** 14])
    else:
        n = ri(2, 10 ** 6)
    return f'{n}\n'


@gen('PTNS')
def _(t):
    n = co(t, ri(1, 1000), ri(1, 3 * 10 ** 4), 3 * 10 ** 5)
    return f'{n}\n{day(n, 2, 5 * 10 ** 6)}\n'


@gen('CHUSO0')
def _(t):
    return f'{ri(1, 10 ** 5 if lon(t) else 20)}\n'


@gen('UOCCP')
def _(t):
    if lon(t):
        n = R.choice([ri(1, 10 ** 12), 999966000289, 2 ** 39, 720720 * 10 ** 6, 999999999989])
    else:
        n = ri(1, 10 ** 6)
    return f'{n}\n'


@gen('SORTTANG', 'SORTGIAM')
def _(t):
    n = co(t, ri(1, 1000), ri(1, 3 * 10 ** 4), 3 * 10 ** 5)
    return f'{n} {ri(1, n)}\n{day(n, -10 ** 9, 10 ** 9) if t < 0.8 else day(n, -5, 5)}\n'


@gen('CHON')
def _(t):
    n = co(t, ri(3, 20), ri(3, 10 ** 4), 10 ** 5)
    hs = '\n'.join(f'{ten_nguoi()}\n{ri(0, 10)} {ri(0, 10)}' for _ in range(n))
    return f'{n}\n{hs}\n'


@gen('XUATHIEN')
def _(t):
    m, n = co(t, (ri(1, 1000), ri(1, 1000)), (ri(1, 2 * 10 ** 4), ri(1, 2 * 10 ** 4)), (10 ** 5, 10 ** 5))
    hi = 10 ** 9 if R.random() < 0.5 else 2 * max(m, n)
    b = sorted(ri(-hi, hi) for _ in range(n))
    return f'{m} {n}\n' + '\n'.join(str(ri(-hi, hi)) for _ in range(m)) + '\n' + '\n'.join(map(str, b)) + '\n'


@gen('BACTHANG1')
def _(t):
    return f'{ri(2, 50 if lon(t) else 15)}\n'


@gen('LIQLIS')
def _(t):
    n = ri(1, 10 ** 5 if t > 0.7 else (1000 if lon(t) else 20))
    hi = 10 ** 9 if R.random() < 0.6 else n
    return f'{n}\n{day(n, -hi, hi)}\n'


@gen('LINEGAME')
def _(t):
    n = co(t, ri(1, 20), ri(1, 3 * 10 ** 4), 3 * 10 ** 5)
    return f'{n}\n{day(n, 1, 10 ** 4)}\n'


@gen('BBAG')
def _(t):
    n, m = (ri(1000, 2000), ri(1000, 2000)) if lon(t) else (ri(1, 30), ri(1, 999))
    return f'{n} {m}\n' + '\n'.join(f'{ri(1, 1000 if lon(t) else 100)} {ri(1, 1000)}' for _ in range(n)) + '\n'


@gen('QBSTR')
def _(t):
    bang = R.choice(['ab', 'abc', string.ascii_lowercase + string.digits])
    L = 254 if lon(t) else ri(1, 20)
    return f'{chu(ri(1, L), bang)}\n{chu(ri(1, L), bang)}\n'


@gen('NKPALIN')
def _(t):
    bang = R.choice(['ab', 'abc', string.ascii_lowercase])
    return chu(ri(1, 2000 if lon(t) else 30), bang) + '\n'


@gen('RUTTIEN1')
def _(t):
    m = ri(0, 100 if lon(t) else 20)
    return f'{m} ' + ' '.join(str(ri(1, max(1, m if R.random() < 0.3 else min(m, 10)))) for _ in range(4)) + '\n'


@gen('RUTTIEN2')
def _(t):
    m, n = (ri(50, 100), ri(5, 10)) if lon(t) else (ri(0, 30), ri(1, 5))
    return f'{m} {n}\n' + '\n'.join(str(ri(1, max(1, min(m, 20)))) for _ in range(n)) + '\n'


@gen('RUTTIEN3')
def _(t):
    m, n = (ri(500, 1000), ri(30, 50)) if lon(t) else (ri(1, 200), ri(1, 18))
    return f'{m} {n}\n' + '\n'.join(str(ri(1, m)) for _ in range(n)) + '\n'


@gen('RUTTIEN4')
def _(t):
    n, m = ri(1, 10 if lon(t) else 6), ri(1, 999 if lon(t) else 60)
    return f'{n} {m}\n' + '\n'.join(str(ri(1, max(1, min(m - 1, m // 2 + 1)))) for _ in range(n)) + '\n'


@gen('POWER')
def _(t):
    T = ri(1, 10)
    rows = []
    for _ in range(T):
        a, n = (ri(0, 10 ** 18), ri(0, 10 ** 18)) if lon(t) else (ri(0, 100), ri(0, 10 ** 5))
        if a + n == 0:
            n = 1
        rows.append(f'{a} {n}')
    return f'{T}\n' + '\n'.join(rows) + '\n'


@gen('STACK', 'QUEUE860')
def _(t):
    n = ri(1, 99)
    ops, sz = [], 0
    for _ in range(n):
        if sz == 0 and R.random() < (0.97 if t < 0.9 else 0.5):
            op = 0
        else:
            op = 0 if R.random() < 0.55 else 1
        if op == 0:
            ops.append(f'0 {ri(1, 9 if t < 0.5 else 1000)}')
            sz += 1
        else:
            ops.append('1')
            sz -= 1
    return f'{n}\n' + '\n'.join(ops) + '\n'


@gen('MINIMUM')
def _(t):
    n = co(t, ri(1, 1000), ri(1, 3 * 10 ** 4), 5 * 10 ** 5)
    return f'{n} {ri(1, n)}\n{day(n, 1, 10 ** 6)}\n'


@gen('MLT')
def _(t):
    m, n = (ri(50, 100), ri(50, 100)) if lon(t) else (ri(1, 10), ri(1, 10))
    p = R.choice([0.3, 0.5, 0.7, 1.0 if t > 0.95 else 0.6])
    return f'{m} {n}\n' + '\n'.join(' '.join('1' if R.random() < p else '0' for _ in range(n)) for _ in range(m)) + '\n'


@gen('QBHEAP')
def _(t):
    L = ri(1, 5 * 10 ** 4 if lon(t) else 30)
    hi = 10 ** 9 if R.random() < 0.5 else 50
    return '\n'.join('-' if R.random() < 0.2 else f'+{ri(1, hi)}' for _ in range(L)) + '\n'


@gen('QUERY')
def _(t):
    n, m = co(t, (ri(1, 1000), ri(1, 1000)), (ri(1, 2 * 10 ** 4), 2 * 10 ** 4), (10 ** 5, 10 ** 5))
    qs = []
    for _ in range(m):
        if R.random() < 0.5:
            qs.append(f'S {ri(1, n)} {ri(0, 10 ** 9)}')
        else:
            qs.append(f'Q {doan(n)}')
    return f'{n} {m}\n' + '\n'.join(qs) + '\n'


# ---------------------------------------------------------------- chạy
def bien_dich(ma):
    os.makedirs(BUILD, exist_ok=True)
    exe = os.path.join(BUILD, ma)
    src = os.path.join(ROOT, ma, f'{ma}.cpp')
    subprocess.run(['g++', '-std=c++17', '-O2', '-w', f'-I{INC}', src, '-o', exe], check=True)
    return [exe]


def doc_vi_du(ma):
    f = os.path.join(ROOT, ma, 'vi-du.txt')
    if not os.path.exists(f):
        return []
    phan = open(f, encoding='utf-8').read().split('\n=====\n')
    return [p for p in phan if p.strip()]


def sinh(ma):
    if ma not in G:
        print(f'{ma}: chưa có bộ sinh, bỏ qua')
        return
    R.seed(f'phan2-{ma}')
    cmd = ['python3', os.path.join(ROOT, ma, f'{ma}.py')] if ma in DUNG_PY else bien_dich(ma)
    d = os.path.join(ROOT, ma, 'tests')
    os.makedirs(d, exist_ok=True)
    for f in os.listdir(d):
        os.remove(os.path.join(d, f))
    inps = doc_vi_du(ma)[:3]
    for i in range(len(inps), SO_TEST):
        t = (i - len(doc_vi_du(ma)[:3])) / max(1, SO_TEST - 1 - len(doc_vi_du(ma)[:3]))
        inp = G[ma](t)
        for _ in range(100):            # tránh test trùng (vd. TIMUOC từng có test 08 = 09)
            if inp not in inps:
                break
            inp = G[ma](t)
        inps.append(inp)
    for i, inp in enumerate(inps, 1):
        p = subprocess.run(cmd, input=inp, capture_output=True, text=True, timeout=120, cwd=BUILD)
        if p.returncode != 0:
            raise SystemExit(f'{ma} test {i}: lời giải mẫu lỗi\n{p.stderr[-500:]}')
        open(os.path.join(d, f'{i:02d}.inp'), 'w').write(inp)
        open(os.path.join(d, f'{i:02d}.out'), 'w').write(p.stdout)
    print(f'{ma}: {len(inps)} test')


if __name__ == '__main__':
    ds = sys.argv[1:] or sorted(d for d in os.listdir(ROOT) if os.path.isdir(os.path.join(ROOT, d)))
    loi = []
    for ma in ds:
        try:
            sinh(ma)
        except (SystemExit, subprocess.SubprocessError, subprocess.CalledProcessError) as e:
            print(f'{ma}: LỖI {e}'[:600])
            loi.append(ma)
    print('Lỗi:', loi or 'không')
