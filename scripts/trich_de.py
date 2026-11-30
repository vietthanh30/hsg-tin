#!/usr/bin/env python3
"""Trích đề gốc từng bài trong file PDF bộ đề Hà Nội thành ảnh PNG.

Cách dùng:
    pip install pymupdf
    python3 scripts/trich_de.py "/đường/dẫn/Bo de Ha Noi debai.pdf" phan-3-phan-dang-de/de-goc

Mỗi bài "Bài N. MA_BAI ..." được cắt từ tiêu đề bài tới tiêu đề bài kế tiếp (hoặc tới
phần mở đầu của đề thi kế tiếp), bỏ header/footer của trang, ghép các đoạn (nếu bài
kéo dài qua nhiều trang) thành một ảnh <MA_BAI>.png.
"""
import re
import sys
from pathlib import Path

import pymupdf

TOP, BOTTOM = 55, 738            # vùng nội dung (bỏ header "chuyentin.pro" và footer số trang)
FIRST_PAGE = 5                   # bỏ trang bìa + mục lục (đánh số từ 0)
ZOOM = 2.0                       # độ phân giải ảnh (2 = ~144 dpi)
MARGIN = 4

HEAD = re.compile(r"^Bài\s+(\d+)\.\s*([A-Z][A-Z0-9]*)?")
EXAM = re.compile(r"^BỘ ĐỀ THI MÔN TIN HỌC")


def lines_of(page):
    """Các dòng chữ trong vùng nội dung; gộp các mảnh cùng độ cao (ví dụ 'Bài 1.' + 'CATHINH ...')."""
    pieces = []
    for b in page.get_text("dict")["blocks"]:
        for ln in b.get("lines", []):
            text = "".join(s["text"] for s in ln["spans"]).strip()
            x0, y0, y1 = ln["bbox"][0], ln["bbox"][1], ln["bbox"][3]
            if text and TOP <= y0 and y1 <= BOTTOM + 2:
                pieces.append((y0, y1, x0, text))
    rows = []                    # [y0, y1, [(x, text)]]: gộp các mảnh chồng lấn theo chiều dọc
    for y0, y1, x, text in sorted(pieces):
        if rows and y0 < rows[-1][1] - 2:
            rows[-1][1] = max(rows[-1][1], y1)
            rows[-1][2].append((x, text))
        else:
            rows.append([y0, y1, [(x, text)]])
    return [(y0, " ".join(t for _, t in sorted(parts))) for y0, _, parts in rows]


def main(pdf_path, out_dir):
    doc = pymupdf.open(pdf_path)
    out = Path(out_dir)
    out.mkdir(parents=True, exist_ok=True)

    # Các mốc: (trang, y, loại, số bài, mã bài)
    marks = []
    for pno in range(FIRST_PAGE, len(doc)):
        for y, text in lines_of(doc[pno]):
            m = HEAD.match(text)
            if m and "...." not in text:
                marks.append((pno, y, "bai", int(m.group(1)), m.group(2)))
            elif EXAM.match(text):
                marks.append((pno, y, "de", None, None))
    marks.append((len(doc) - 1, BOTTOM, "end", None, None))

    made = []
    for i, (pno, y, kind, num, code) in enumerate(marks):
        if kind != "bai" or not code:
            continue
        end_p, end_y = marks[i + 1][0], marks[i + 1][1]
        # các đoạn cần cắt
        segs = []
        p, top = pno, y - MARGIN
        while True:
            bottom = end_y - MARGIN if p == end_p else BOTTOM
            if bottom - top > 8:
                segs.append((p, pymupdf.Rect(0, top, doc[p].rect.width, bottom)))
            if p == end_p:
                break
            p, top = p + 1, TOP
        # ghép các đoạn vào một trang PDF mới rồi xuất PNG
        width = doc[pno].rect.width
        height = sum(r.height for _, r in segs)
        tmp = pymupdf.open()
        page = tmp.new_page(width=width, height=height)
        cur = 0
        for p, r in segs:
            page.show_pdf_page(pymupdf.Rect(0, cur, width, cur + r.height), doc, p, clip=r)
            cur += r.height
        pix = page.get_pixmap(matrix=pymupdf.Matrix(ZOOM, ZOOM), alpha=False)
        # cắt bỏ khoảng trắng thừa phía dưới
        stride, data = pix.stride, pix.samples
        white = b"\xff" * stride
        last = pix.height - 1
        while last > 0 and data[last * stride:(last + 1) * stride] == white:
            last -= 1
        keep = min(pix.height, last + 1 + int(10 * ZOOM))
        if keep < pix.height:
            pix = page.get_pixmap(matrix=pymupdf.Matrix(ZOOM, ZOOM), alpha=False,
                                  clip=pymupdf.Rect(0, 0, width, keep / ZOOM))
        pix.save(out / f"{code}.png")
        made.append((num, code, len(segs)))

    for num, code, k in made:
        print(f"Bài {num:2d}  {code:12s} {k} đoạn")
    print(f"Đã tạo {len(made)} ảnh trong {out}")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        print(__doc__)
        sys.exit(1)
    main(sys.argv[1], sys.argv[2])
