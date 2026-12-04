#!/usr/bin/env python3
"""Xuất test của Phần 3 và Phần 4 sang cấu trúc thư mục của Themis.

    python3 scripts/xuat_themis.py              -> tất cả bài
    python3 scripts/xuat_themis.py VOTE DNA     -> một số bài

Kết quả ở .build/themis/  (và file nén .build/themis.zip để chép sang máy Windows):

    themis/
    ├── VOTE/
    │   ├── Test01/  VOTE.INP  VOTE.OUT
    │   ├── Test02/  ...
    └── DNA/ ...

Trong Themis: chọn thư mục đề thi = .build/themis (hoặc thư mục giải nén),
Themis tự nhận mỗi thư mục con là một bài và mỗi Test.. là một test.
Giới hạn thời gian / bộ nhớ đặt trong Themis cho từng bài.
"""
import os, sys, glob, shutil

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRCS = [os.path.join(ROOT, "phan-3-phan-dang-de", "loi-giai"), os.path.join(ROOT, "phan-4-de-thi", "loi-giai")]

def src_of(bai):
    for s in SRCS:
        if os.path.isdir(os.path.join(s, bai)):
            return s
    return SRCS[0]
OUT = os.path.join(ROOT, ".build", "themis")

def main(names):
    if not names:
        names = sorted(d for S in SRCS for d in os.listdir(S) if os.path.isdir(os.path.join(S, d, "tests")))
        shutil.rmtree(OUT, ignore_errors=True)
    tong = 0
    for bai in names:
        tests = sorted(glob.glob(os.path.join(src_of(bai), bai, "tests", "*.inp")))
        if not tests:
            print(f"Bỏ qua {bai}: không có test"); continue
        dich = os.path.join(OUT, bai)
        shutil.rmtree(dich, ignore_errors=True)
        for k, inp in enumerate(tests, 1):
            d = os.path.join(dich, f"Test{k:02d}")
            os.makedirs(d)
            shutil.copy(inp, os.path.join(d, f"{bai}.INP"))
            shutil.copy(inp[:-4] + ".out", os.path.join(d, f"{bai}.OUT"))
        tong += len(tests)
        print(f"{bai}: {len(tests)} test")
    shutil.make_archive(OUT, "zip", OUT)
    print(f"Xong: {len(names)} bài, {tong} test -> {OUT}/ và {OUT}.zip")

if __name__ == "__main__":
    main(sys.argv[1:])
