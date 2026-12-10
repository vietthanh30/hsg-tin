#!/usr/bin/env python3
"""Xuất test của Phần 2, Phần 3 và Phần 4 sang định dạng dữ liệu bài của DMOJ (thư mục dmoj-test/).

    python3 scripts/xuat_dmoj.py              -> tất cả bài
    python3 scripts/xuat_dmoj.py VOTE DNA     -> một số bài

Test gốc trong loi-giai/<MA_BAI>/tests/ giữ nguyên. Kết quả:

    dmoj-test/
    ├── vote/
    │   ├── init.yml     khai báo test, điểm, checker
    │   └── vote.zip     01.inp, 01.out, 02.inp, ...
    └── dna/ ...

Mã bài DMOJ chỉ gồm chữ thường và số, nên thư mục đặt theo mã bài viết thường.
Chép mỗi thư mục vào DMOJ_PROBLEM_DATA_ROOT trên máy chủ (hoặc tải file zip qua
trang "Sửa dữ liệu test" của bài). Giới hạn thời gian / bộ nhớ đặt trên trang sửa bài.
"""
import os, sys, glob, shutil, zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRCS = [os.path.join(ROOT, "phan-3-phan-dang-de", "loi-giai"), os.path.join(ROOT, "phan-4-de-thi", "loi-giai"),
        os.path.join(ROOT, "phan-2-thuat-toan", "loi-giai")]   # Phần 3 trước: bài trùng mã (EVENPAIR) lấy test Phần 3
OUT = os.path.join(ROOT, "dmoj-test")
NGAY = (2026, 1, 1, 0, 0, 0)   # ngày cố định trong zip: chạy lại không làm đổi file nếu test không đổi


def src_of(bai):
    for s in SRCS:
        if os.path.isdir(os.path.join(s, bai, "tests")):
            return s
    return None


def doc_subtask(f, ten_test):
    """subtask.txt: mỗi dòng "điểm | test | điều kiện", test viết "01-11 14" -> danh sách nhóm test."""
    nhom = []
    for dong in open(f, encoding="utf-8"):
        dong = dong.split("#", 1)[0].strip()
        if not dong:
            continue
        diem, tests = [x.strip() for x in dong.split("|")[:2]]
        ds = []
        for phan in tests.split():
            a, _, b = phan.partition("-")
            ds += [f"{i:02d}" for i in range(int(a), int(b or a) + 1)]
        nhom.append((int(diem), ds))
    tat_ca = [x for _, ds in nhom for x in ds]
    if sorted(tat_ca) != sorted(ten_test) or len(set(tat_ca)) != len(tat_ca):
        raise SystemExit(f"{f}: mỗi test phải thuộc đúng một subtask (có {sorted(ten_test)}, khai báo {tat_ca})")
    return nhom


def xuat(bai):
    src = src_of(bai)
    if src is None:
        print(f"Bỏ qua {bai}: không có test")
        return 0
    tests = sorted(glob.glob(os.path.join(src, bai, "tests", "*.inp")))
    ma = bai.lower()
    dich = os.path.join(OUT, ma)
    shutil.rmtree(dich, ignore_errors=True)
    os.makedirs(dich)

    # Nén test: giữ nguyên tên 01.inp, 01.out, ...
    with zipfile.ZipFile(os.path.join(dich, f"{ma}.zip"), "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        for inp in tests:
            for f in (inp, inp[:-4] + ".out"):
                info = zipfile.ZipInfo(os.path.basename(f), NGAY)
                info.compress_type = zipfile.ZIP_DEFLATED
                info.external_attr = 0o644 << 16
                with open(f, "rb") as fi:
                    z.writestr(info, fi.read())

    # init.yml: mỗi test 1 điểm (chấm từng phần kiểu Themis), so sánh theo từ
    dong = [f"# {bai} – sinh bởi scripts/xuat_dmoj.py từ {os.path.relpath(os.path.join(src, bai, 'tests'), ROOT)}/",
            f"archive: {ma}.zip",
            "checker: checker.py" if os.path.exists(os.path.join(src, bai, "checker.py")) else "checker: standard",
            "test_cases:"]
    f_st = os.path.join(src, bai, "subtask.txt")
    if os.path.exists(f_st):
        # Chấm theo subtask: đúng hết các test trong nhóm mới được điểm nhóm (thể thức IOI)
        for diem, ds in doc_subtask(f_st, [os.path.basename(i)[:-4] for i in tests]):
            dong += [f"  - points: {diem}", "    batched:"] + [f"      - {{in: {x}.inp, out: {x}.out}}" for x in ds]
    else:
        for inp in tests:
            t = os.path.basename(inp)[:-4]
            dong.append(f"  - {{in: {t}.inp, out: {t}.out, points: 1}}")
    # Bài có nhiều đáp án đúng: checker Python (dmoj gọi check(process_output, judge_output, judge_input, ...))
    if os.path.exists(os.path.join(src, bai, "checker.py")):
        shutil.copy(os.path.join(src, bai, "checker.py"), os.path.join(dich, "checker.py"))
    with open(os.path.join(dich, "init.yml"), "w") as f:
        f.write("\n".join(dong) + "\n")
    print(f"{ma}: {len(tests)} test")
    return len(tests)


def main(names):
    if not names:
        names = sorted({d for S in SRCS for d in os.listdir(S) if os.path.isdir(os.path.join(S, d, "tests"))})
        for d in os.listdir(OUT) if os.path.isdir(OUT) else []:
            if os.path.isdir(os.path.join(OUT, d)):
                shutil.rmtree(os.path.join(OUT, d))
    os.makedirs(OUT, exist_ok=True)
    tong = sum(xuat(b) for b in names)
    print(f"Xong: {len(names)} bài, {tong} test -> {os.path.relpath(OUT, ROOT)}/")


if __name__ == "__main__":
    main(sys.argv[1:])
