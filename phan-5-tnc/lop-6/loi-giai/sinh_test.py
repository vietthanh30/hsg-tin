#!/usr/bin/env python3
# Sinh test cho 6 bài xâu lớp 6 (STR001–STR006): 10 test/bài, đáp án tính độc lập trong file này
# rồi đối chiếu với <MA>.cpp và <MA>.py.
#   python3 phan-5-tnc/lop-6/loi-giai/sinh_test.py
import os
import random
import string
import subprocess

ROOT = os.path.dirname(os.path.abspath(__file__))
INC = os.path.join(ROOT, '..', '..', '..', 'scripts', 'include')
BUILD = os.path.join(ROOT, '..', '..', '..', '.build', 'tnc6')
R = random.Random('tnc-lop-6-xau')
CHU = string.ascii_letters
IN_DUOC = string.ascii_letters + string.digits + ' .,;:!?-+*/()[]@#'


def xau(n, bang=IN_DUOC):
    # Không có dấu cách ở đầu, cuối xâu
    s = ''.join(R.choice(bang) for _ in range(n)).strip()
    return s or 'a'


def doi_xung(n, bang=string.ascii_lowercase):
    nua = ''.join(R.choice(bang) for _ in range(n // 2))
    giua = R.choice(bang) if n % 2 else ''
    return nua + giua + nua[::-1]


def thuong(n):
    return ''.join(R.choice(string.ascii_lowercase) for _ in range(n))


TEST = {
    'STR001': ['abc', 'x', 'Hello World', 'Tin hoc 6', 'Ha Noi 2026!', xau(50), xau(200), xau(1000),
               'a b c d e f g h k', xau(999, string.digits + ' ')],
    'STR002': ['a', 'b', 'z', 'A', 'M', 'Z', 'x', 'q', 'K', 'h'],
    'STR003': ['abcdefghik', 'tinhocvanguoi', 'abcdefghi', 'hocsinhgioi', 'archimedes',
               thuong(20), thuong(100), thuong(500), thuong(1000), 'zzzzzzzzz'],
    'STR004': ['abc123', 'Tin hoc 6', 'khong co chu so', '0123456789', '2026', 'a1b2c3 d4e5',
               xau(100), xau(500), xau(1000, string.digits), xau(1000, string.ascii_letters + ' ')],
    'STR005': ['abc', 'a', 'Hello World', 'Tin hoc 6', '12345', 'racecar', xau(50), xau(300), xau(1000),
               'Nam 2026 hoc Tin'],
    'STR006': ['aba', 'abc', 'a', 'ab', 'abba', 'Aba', 'racecar', doi_xung(999), doi_xung(1000),
               doi_xung(500)[:-1] + 'z'],
}


def dap_an(ma, s):
    if ma == 'STR001':
        return s[-1]
    if ma == 'STR002':
        return s * 10
    if ma == 'STR003':
        return f'{s[4].upper()} {s[8].upper()}'
    if ma == 'STR004':
        return str(sum(c.isdigit() for c in s))
    if ma == 'STR005':
        return s[::-1]
    return '1' if s == s[::-1] else '0'


def chay(cmd, inp):
    return subprocess.run(cmd, input=inp, capture_output=True, text=True, timeout=10).stdout.rstrip('\n')


def main():
    os.makedirs(BUILD, exist_ok=True)
    for ma, ds in TEST.items():
        exe = os.path.join(BUILD, ma)
        subprocess.run(['g++', '-std=c++17', '-O2', f'-I{INC}', os.path.join(ROOT, ma, f'{ma}.cpp'), '-o', exe], check=True)
        d = os.path.join(ROOT, ma, 'tests')
        os.makedirs(d, exist_ok=True)
        for f in os.listdir(d):
            os.remove(os.path.join(d, f))
        for i, s in enumerate(ds, 1):
            assert 1 <= len(s) <= 1000 and s == s.strip(), (ma, i)
            inp = s + '\n'
            out = dap_an(ma, s)
            assert chay([exe], inp) == out, (ma, i, 'C++')
            assert chay(['python3', os.path.join(ROOT, ma, f'{ma}.py')], inp) == out, (ma, i, 'Python')
            open(os.path.join(d, f'{i:02d}.inp'), 'w').write(inp)
            open(os.path.join(d, f'{i:02d}.out'), 'w').write(out + '\n')
        print(f'{ma}: {len(ds)} test, C++ và Python khớp đáp án')


if __name__ == '__main__':
    main()
