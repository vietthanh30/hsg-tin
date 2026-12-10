#!/usr/bin/env python3
# Sinh test cho Đề kiểm tra số 1 (HSG 9 TP Đà Nẵng 2022–2023): UTS, DKT, NTDX.
#   python3 phan-4-de-thi/loi-giai/sinh_test_dkt01.py
# Tỉ lệ test theo giới hạn trong đề (UTS 70/20/10 %, NTDX 50/30/20 %). Đáp án từ <MA>.cpp (code trong đề),
# đối chiếu <MA>.py và – với test nhỏ – lời giải vét cạn độc lập. TONGHV dùng chung bộ test Phần 2.
import os
import random
import string
import subprocess

ROOT = os.path.dirname(os.path.abspath(__file__))
INC = os.path.join(ROOT, '..', '..', 'scripts', 'include')
BUILD = os.path.join(ROOT, '..', '..', '.build', 'dkt01')
R = random.Random('de-kiem-tra-01')


def la_nt(a):
    if a < 2:
        return False
    i = 2
    while i * i <= a:
        if a % i == 0:
            return False
        i += 1
    return True


def trau_uts(x):
    return max(d for d in range(1, x) if x % d == 0)


def trau_ntdx(x):
    return sum(1 for v in range(11, x) if str(v) == str(v)[::-1] and la_nt(v))


def trau_dkt(s):
    return sum(1 for c in set(s) if s.count(c) > 1)


def xau(n):
    bang = string.ascii_letters + string.digits + ' .,;:!?-+*/()[]'
    return ''.join(R.choice(bang) for _ in range(n)).strip() or 'a'


TEST = {
    # 7 test x ≤ 10^6 (70 %), 2 test x ≤ 10^8 (20 %), 1 test x ≤ 10^10 (10 %)
    'UTS': [10, 2, 97, 1000, 999983 * 1, 994009, 720720,
            99999989, 9999 * 9973,
            99991 * 99989],
    # 5 test x ≤ 10^4 (50 %), 3 test x ≤ 10^6 (30 %), 2 test x ≤ 10^10 (20 %)
    'NTDX': [150, 1, 12, 132, 10000,
             101, 30000, 10 ** 6,
             R.randint(10 ** 8, 10 ** 9), 10 ** 10],   # số đối xứng 10 chữ số chia hết cho 11: x trong [10^9, 10^10] đều ra 5949
    'DKT': ['abcbMbdmccccd', 'a', 'aA', 'aaaa', 'Hello World', 'the quick brown fox jumps over the lazy dog',
            xau(80), xau(255), ''.join(R.choice('ab ') for _ in range(255)).strip(),
            ''.join(chr(c) for c in range(33, 127)) + ''.join(chr(c) for c in range(33, 127))[:161]],
}
TRAU = {'UTS': (trau_uts, 10 ** 6), 'NTDX': (trau_ntdx, 10 ** 6), 'DKT': (trau_dkt, None)}


def chay(cmd, inp):
    return subprocess.run(cmd, input=inp, capture_output=True, text=True, timeout=60, cwd=BUILD).stdout.strip()


def main():
    os.makedirs(BUILD, exist_ok=True)
    for ma, ds in TEST.items():
        exe = os.path.join(BUILD, ma)
        subprocess.run(['g++', '-std=c++17', '-O2', f'-I{INC}', os.path.join(ROOT, ma, f'{ma}.cpp'), '-o', exe], check=True)
        d = os.path.join(ROOT, ma, 'tests')
        os.makedirs(d, exist_ok=True)
        for f in os.listdir(d):
            os.remove(os.path.join(d, f))
        trau, gioi_han = TRAU[ma]
        so_trau = 0
        for i, v in enumerate(ds, 1):
            inp = f'{v}\n'
            out = chay([exe], inp)
            py = chay(['python3', os.path.join(ROOT, ma, f'{ma}.py')], inp)
            assert out == py, (ma, i, out, py)
            if gioi_han is None or v <= gioi_han:
                assert str(trau(v)) == out, (ma, i, 'vét cạn', trau(v), out)
                so_trau += 1
            open(os.path.join(d, f'{i:02d}.inp'), 'w').write(inp)
            open(os.path.join(d, f'{i:02d}.out'), 'w').write(out + '\n')
        print(f'{ma}: {len(ds)} test, C++ = Python, {so_trau} test khớp vét cạn')


if __name__ == '__main__':
    main()
