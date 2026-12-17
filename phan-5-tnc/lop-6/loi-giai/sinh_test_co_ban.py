#!/usr/bin/env python3
# Sinh test cho 4 bài cơ bản lớp 6 (NM001–NM004): 10 test/bài, đáp án tính độc lập trong file này
# rồi đối chiếu với <MA>.cpp và <MA>.py.
#   python3 phan-5-tnc/lop-6/loi-giai/sinh_test_co_ban.py
import os
import random
import subprocess

ROOT = os.path.dirname(os.path.abspath(__file__))
INC = os.path.join(ROOT, '..', '..', '..', 'scripts', 'include')
BUILD = os.path.join(ROOT, '..', '..', '..', '.build', 'tnc6')
R = random.Random('tnc-lop-6-co-ban')
MAX = 10 ** 9


def r(lo, hi):
    return R.randint(lo, hi)


def nm001():
    # Tổng hai số, |a|, |b| <= 10^9
    cap = [(3, 5), (0, 0), (-7, 4), (123, 877), (-100, -250),
           (MAX, MAX), (-MAX, -MAX), (MAX, -MAX)]
    cap += [(r(-MAX, MAX), r(-MAX, MAX)) for _ in range(2)]
    return [(f'{a} {b}', a + b) for a, b in cap]


def nm002():
    # Tổng 1 + 2 + ... + n, 1 <= n <= 10^6
    ds = [10, 1, 2, 100, 999, 65536, r(1000, 99999), r(100000, 999999), 999999, 10 ** 6]
    return [(str(n), n * (n + 1) // 2) for n in ds]


def nm003():
    # Số lớn hơn, |a|, |b| <= 10^9
    cap = [(3, 8), (9, 2), (5, 5), (-4, -9), (0, -1), (-MAX, MAX), (MAX, MAX - 1)]
    cap += [(r(-MAX, MAX), r(-MAX, MAX)) for _ in range(3)]
    return [(f'{a} {b}', max(a, b)) for a, b in cap]


def nm004():
    # Tiền thừa: x đồng, y bút, giá p; 1 <= y <= 1000, 1 <= p <= 10^6, y * p <= x <= 10^9
    bo = [(50000, 3, 7000), (20000, 4, 5000), (100000, 1, 3500), (10, 10, 1),
          (MAX, 1000, 10 ** 6), (MAX, 1, 1)]
    while len(bo) < 10:
        y, p = r(1, 1000), r(1, 10 ** 6)
        if y * p <= MAX:
            bo.append((r(y * p, MAX), y, p))
    return [(f'{x} {y} {p}', x - y * p) for x, y, p in bo]


BAI = {'NM001': nm001, 'NM002': nm002, 'NM003': nm003, 'NM004': nm004}


def chay(cmd, inp):
    return subprocess.run(cmd, input=inp, capture_output=True, text=True, timeout=10).stdout.strip()


def main():
    os.makedirs(BUILD, exist_ok=True)
    for ma, sinh in BAI.items():
        exe = os.path.join(BUILD, ma)
        subprocess.run(['g++', '-std=c++17', '-O2', f'-I{INC}', os.path.join(ROOT, ma, f'{ma}.cpp'), '-o', exe],
                       check=True)
        td = os.path.join(ROOT, ma, 'tests')
        os.makedirs(td, exist_ok=True)
        tests = sinh()
        for i, (inp, out) in enumerate(tests, 1):
            inp, out = inp + '\n', f'{out}\n'
            with open(os.path.join(td, f'{i:02d}.inp'), 'w') as f:
                f.write(inp)
            with open(os.path.join(td, f'{i:02d}.out'), 'w') as f:
                f.write(out)
            for cmd in ([exe], ['python3', os.path.join(ROOT, ma, f'{ma}.py')]):
                kq = chay(cmd, inp)
                assert kq == out.strip(), f'{ma} test {i:02d} {cmd[-1]}: {kq!r} != {out.strip()!r}'
        print(ma, len(tests), 'test – C++ và Python khớp đáp án')


main()
