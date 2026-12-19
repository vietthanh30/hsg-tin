# Ôn thi Học sinh giỏi Tin học lớp 9 – Lập trình C++ / Python

Bộ tài liệu ôn thi HSG Tin học THCS (hướng tới kỳ thi HSG lớp 9 TP Hà Nội, Tin học trẻ, tuyển sinh 10 chuyên Tin), gồm **4 phần**:

| Phần | Nội dung | Vào học |
|---|---|---|
| **1. Kiến thức để thi** | Ngôn ngữ + kỹ năng thi, **hai bản C++ và Python**: nhập/xuất, tràn số (C++) / bẫy chia và tốc độ (Python), xâu, STL / thư viện chuẩn, độ phức tạp, chiến thuật subtask. Mỗi bài có lý thuyết, code mẫu, bài tập + lời giải | [phan-1-kien-thuc](phan-1-kien-thuc/README.md) |
| **2. Thuật toán tham khảo** | Toàn văn *Cẩm nang thuật toán* (14 chương, 65 bài luyện) + bản PDF đầy đủ, **hai bản**: C++ (chép nguyên văn, code mẫu C++/Pascal) và Python (code viết lại, đã chạy thử): kỹ thuật nhập/xuất, số lớn, công thức toán, mảng đếm, đoạn con, bảng con, số học, tổ hợp, sắp xếp – TKNP, QHĐ, quay lui – chia để trị, stack/queue/deque, loang, CTDL nâng cao | [phan-2-thuat-toan](phan-2-thuat-toan/README.md) |
| **3. Phân dạng đề thi** | 90 bài: bộ đề Hà Nội 2015–2025 và 26 bài mới (HSG 2026, chuyên Tin KHTN/ĐHSP 2025–2026, Tin học trẻ 2024) chia thành 7 dạng theo Tập 2, hướng giải + subtask từng bài, **code C++/Python lấy từ *Tuyển tập đề thi Tin 9*** (79 bài) cùng bộ test cho cả 90 bài | [phan-3-phan-dang-de](phan-3-phan-dang-de/README.md) |
| **4. Đề thi thử** | **20 đề theo *Tuyển tập đề thi Tin 9*** (HSG lớp 9 Hà Nội 2016–2026, tuyển sinh 10 chuyên Tin KHTN/ĐHSP, Tin học trẻ): mỗi đề một file gồm đề từng bài và lời giải ẩn (hướng giải, code C++/Python, bộ test); thêm đề kiểm tra số 2 (CDIV, GIFT, GAME) | [phan-4-de-thi](phan-4-de-thi/README.md) |
| **5. Tin nâng cao** | Lớp 6: 4 bài cơ bản (NM001–NM004: tổng hai số, tổng 1..n, số lớn hơn, tiền thừa), 6 bài xâu kí tự (STR001–STR006), 10 bài hàm (CB001–CB010: UCLN, BCNN, số nguyên tố) – đề bổ sung khuôn dạng, giới hạn, ví dụ; lời giải C++/Python, 10 test/bài; đã nạp lên HSG Judge (nhóm bài *Tin nâng cao lớp 6*) | [phan-5-tnc/lop-6](phan-5-tnc/lop-6/README.md) |
| | HSG ADAS: 6 bài mảng một chiều (NGUYENTO, PHANBIET, DAYTANG, DAYCON, DOANCON, DOANCHIA) và 5 bài đề luyện (SOHOC, MISTAKE, BHK, CHIAQUA, HUMBERGER), thêm [24 bài ôn thi HSG 9](phan-5-tnc/hsgadas/bai-tap-hsg-9.md) theo 7 chủ đề – đề từ ảnh/Word, bổ sung giới hạn/ví dụ; lời giải C++/Python, 10–12 test/bài; đã nạp lên HSG Judge dưới tên giáo viên `gv_linhtl` (nhóm bài *HSG ADAS*) | [phan-5-tnc/hsgadas](phan-5-tnc/hsgadas/README.md) |
| **Hệ thống chấm** | Thiết kế, kế hoạch triển khai online judge tiếng Việt: DMOJ gốc (`dmoj-setup/`) hoặc clone VNOJ vào repo `hsg-judge-online` (`vnoj/`); Ubuntu / Rocky / CentOS Stream | [hsg-judge](hsg-judge/README.md) |

## Cấu trúc thư mục

```
.
├── phan-1-kien-thuc/
│   ├── cpp/                   7 bài lý thuyết C++ + bài tập
│   └── python/                7 bài tương ứng cho Python + bài tập
├── phan-2-thuat-toan/
│   ├── cpp/                   14 chương Cẩm nang thuật toán, code C++/Pascal (nguyên văn)
│   ├── python/                14 chương tương ứng, code Python
│   ├── hinh/                  hình minh họa dùng chung
│   ├── loi-giai/<MA_BAI>/     64 bài: de.md, <MA_BAI>.cpp, <MA_BAI>.py, tests/ (sinh bằng sinh_test.py), checker.py (4 bài)
│   └── thuat_toan_NQV.pdf     bản gốc
├── phan-3-phan-dang-de/
│   ├── README.md              thống kê dạng, bản đồ vị trí bài theo năm, chiến lược
│   ├── danh-sach-bai.md       bảng tra 92 mục (90 bài)
│   ├── dang-01 … dang-07      từng dạng: đề đầy đủ (ảnh), dấu hiệu, kỹ thuật, hướng giải
│   ├── de-goc/<MA_BAI>.png    ảnh đề gốc trích từ PDF
│   └── loi-giai/<MA_BAI>/     <MA_BAI>.cpp (88 bài), <MA_BAI>.py (21 bài), bản subtask <MA_BAI>_sub*.cpp/.py,
│                              tests/*.inp, *.out (cả 90 bài)
├── phan-4-de-thi/
│   ├── hsg9-*.md, ts10-*.md,  20 đề theo Tuyển tập đề thi Tin 9: đề + lời giải ẩn
│   │   thtb-*.md
│   ├── de-kiem-tra-02.md      đề dạng chữ + hướng giải ẩn
│   ├── de-goc/                PDF đề gốc
│   └── loi-giai/<MA_BAI>/     <MA_BAI>.cpp, <MA_BAI>.py + tests/
├── phan-5-tnc/lop-6/        Tin nâng cao lớp 6: README (đề xâu), bai-tap-ham.md (đề hàm), Python_bai_tap_*.txt (đề gốc),
│                              loi-giai/STR00k/, CB0kk/ (.cpp, .py, tests/), sinh_test.py, sinh_test_ham.py
├── phan-5-tnc/hsgadas/      HSG ADAS: README (đề bài 1–11), bai-tap-hsg-9.md (đề bài 12–35), hinh/,
│                              loi-giai/<MA>/ (.cpp, .py, tests/), sinh_test.py, sinh_test_hsg9.py
├── dmoj-test/<ma_bai>/        test theo định dạng DMOJ (init.yml + zip), sinh bằng make dmoj
├── hsg-judge/                 hệ thống chấm bài: dmoj-setup/ (DMOJ gốc), vnoj/ (clone VNOJ → repo hsg-judge-online)
└── scripts/
    ├── test.sh                biên dịch và chấm các lời giải
    ├── check_md_code.sh       kiểm tra mọi code mẫu C++ trong tài liệu biên dịch được, code Python đúng cú pháp
    ├── trich_de.py            trích ảnh đề từng bài từ file PDF bộ đề
    └── include/bits/stdc++.h  (chỉ để chạy trên macOS; Windows/MinGW đã có sẵn)
```

## Chạy thử

```bash
make test                 # chấm tất cả lời giải  (hoặc ./scripts/test.sh)
make test BAI=DAYDEN      # chấm một bài
make docs                 # kiểm tra code mẫu C++ và Python trong các file .md
make dmoj                 # xuất test sang định dạng DMOJ (dmoj-test/)
```

Trích lại ảnh đề (ví dụ khi có bản PDF mới):

```bash
pip install pymupdf
python3 scripts/trich_de.py "Bo de Ha Noi debai.pdf" phan-3-phan-dang-de/de-goc
```

Phần 3 dùng nguyên code C++/Python trong *Tuyển tập đề thi Tin 9* (chuyentin.pro) cho 79 bài sách có lời giải; các bản subtask của sách lưu thành `<MA_BAI>_sub1.cpp`, … Code sách được giữ nguyên (tắt các dòng `freopen`); chỗ nào sai (tràn số, đọc ngoài mảng, thiếu trường hợp, chạy quá chậm, dòng in thử còn sót) đã được sửa ngay trong code, có dòng ghi chú `sửa:` nói rõ lỗi gốc. Phần 1 và 9 bài sách không có lời giải viết theo cùng phong cách: đọc bàn phím, in màn hình. Khi đề yêu cầu đọc/ghi file, thêm hai dòng `freopen` (C++) hoặc đổi `sys.stdin`/`sys.stdout` (Python) như hướng dẫn ở [Phần 1 – Bài 1](phan-1-kien-thuc/cpp/01-cau-truc-chuong-trinh-va-nhap-xuat.md).
Đáp án trong test luôn là đáp án đúng: test nhỏ được đối chiếu với lời giải vét cạn viết độc lập (với 26 bài mới: 120 test ngẫu nhiên mỗi bài, sau khi sửa, code của sách khớp vét cạn ở mọi bài); test lớn lấy đáp án từ code đã khớp vét cạn.

## Lộ trình gợi ý (12 tuần)

| Tuần | Học | Luyện đề (Phần 3) |
|---|---|---|
| 1–2 | Phần 1 (bài 1–7) | Dạng 1 – mọi bài 1 của các năm |
| 3 | Chương I–IV | Dạng 3, nhóm 4a |
| 4 | Chương VII–VIII (số học, tổ hợp) | Dạng 2 |
| 5–6 | Chương V–VI (đoạn con, bảng con) | Nhóm 4b |
| 7 | Chương IX (sort, tìm kiếm nhị phân) | Dạng 5 |
| 8 | Chương XI–XIII (quay lui, stack/queue/deque, loang) | Dạng 7 (bài 7.1–7.3) |
| 9–10 | Chương X (quy hoạch động) | Dạng 6, bài 3.7 (XCLN) |
| 11 | Chương XIV (CTDL nâng cao) | Bài 4.11, 7.4, 7.5 (ưu tiên subtask) |
| 12 | Thi thử: mỗi buổi 1 đề trọn vẹn 150 phút (2025 → 2022, [Phần 4](phan-4-de-thi/README.md)), tự chấm bằng bộ test của bài | |

## Nguồn tham khảo
- *Cẩm nang thuật toán* – nội dung Phần 2 (được tác giả cho phép sao chép).
- *Bộ đề thi HSG môn Tin học cấp THCS thành phố Hà Nội* – chuyentin.pro – nguồn đề Phần 3 (ảnh đề trong `de-goc/` chỉ dùng học tập cá nhân, giữ repo ở chế độ private).
