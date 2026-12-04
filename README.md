# Ôn thi Học sinh giỏi Tin học lớp 9 – Lập trình C++ / Python

Bộ tài liệu ôn thi HSG Tin học THCS (hướng tới kỳ thi HSG lớp 9 TP Hà Nội, Tin học trẻ, tuyển sinh 10 chuyên Tin), gồm **4 phần**:

| Phần | Nội dung | Vào học |
|---|---|---|
| **1. Kiến thức để thi** | Ngôn ngữ + kỹ năng thi, **hai bản C++ và Python**: nhập/xuất, tràn số (C++) / bẫy chia và tốc độ (Python), xâu, STL / thư viện chuẩn, độ phức tạp, chiến thuật subtask. Mỗi bài có lý thuyết, code mẫu, bài tập + lời giải | [phan-1-kien-thuc](phan-1-kien-thuc/README.md) |
| **2. Thuật toán tham khảo** | Toàn văn *Cẩm nang thuật toán* (14 chương, 65 bài luyện) + bản PDF đầy đủ, **hai bản**: C++ (chép nguyên văn, code mẫu C++/Pascal) và Python (code viết lại, đã chạy thử): kỹ thuật nhập/xuất, số lớn, công thức toán, mảng đếm, đoạn con, bảng con, số học, tổ hợp, sắp xếp – TKNP, QHĐ, quay lui – chia để trị, stack/queue/deque, loang, CTDL nâng cao | [phan-2-thuat-toan](phan-2-thuat-toan/README.md) |
| **3. Phân dạng đề thi** | 64 bài của bộ đề Hà Nội (2015–2025) chia thành 7 dạng theo Tập 2 (đánh số bài trùng Tập 2), hướng giải + subtask từng bài, **48 lời giải C++ (12 bài có thêm Python) đã kiểm thử** | [phan-3-phan-dang-de](phan-3-phan-dang-de/README.md) |
| **4. Đề thi thử** | Đề kiểm tra trọn vẹn 150 phút để luyện như thi thật (đề kiểm tra số 2: CDIV, GIFT, GAME), hướng giải ẩn, **lời giải C++/Python + bộ test** | [phan-4-de-thi](phan-4-de-thi/README.md) |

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
│   └── thuat_toan_NQV.pdf     bản gốc
├── phan-3-phan-dang-de/
│   ├── README.md              thống kê dạng, bản đồ vị trí bài theo năm, chiến lược
│   ├── danh-sach-bai.md       bảng tra 66 bài
│   ├── dang-01 … dang-07      từng dạng: đề đầy đủ (ảnh), dấu hiệu, kỹ thuật, hướng giải
│   ├── de-goc/<MA_BAI>.png    ảnh đề gốc trích từ PDF
│   └── loi-giai/<MA_BAI>/     <MA_BAI>.cpp (48 bài), <MA_BAI>.py (12 bài) + tests/*.inp, *.out (cả 64 bài)
├── phan-4-de-thi/
│   ├── de-kiem-tra-02.md      đề dạng chữ + hướng giải ẩn
│   ├── de-goc/                PDF đề gốc
│   └── loi-giai/<MA_BAI>/     <MA_BAI>.cpp, <MA_BAI>.py + tests/
├── exe/                       bài tập tự làm: exe/<MA_BAI>/<MA_BAI>.cpp (make bai / make cham)
└── scripts/
    ├── test.sh                biên dịch và chấm các lời giải
    ├── cham.sh                chấm bài tự làm trong exe/
    ├── check_md_code.sh       kiểm tra mọi code mẫu C++ trong tài liệu biên dịch được, code Python đúng cú pháp
    ├── trich_de.py            trích ảnh đề từng bài từ file PDF bộ đề
    └── include/bits/stdc++.h  (chỉ để chạy trên macOS; Windows/MinGW đã có sẵn)
```

## Chạy thử

```bash
make test                 # chấm tất cả lời giải  (hoặc ./scripts/test.sh)
make test BAI=DAYDEN      # chấm một bài
make docs                 # kiểm tra code mẫu C++ và Python trong các file .md
make bai BAI=DAYDEN       # tạo bài tự làm exe/DAYDEN/DAYDEN.cpp từ khung
make cham BAI=DAYDEN      # chấm bài tự làm (test tự tạo + test của bài trong Phần 3)
```

Trích lại ảnh đề (ví dụ khi có bản PDF mới):

```bash
pip install pymupdf
python3 scripts/trich_de.py "Bo de Ha Noi debai.pdf" phan-3-phan-dang-de/de-goc
```

Lời giải mẫu (Phần 1, Phần 3) viết theo phong cách code của *Tuyển tập đề thi Tin 9* (chuyentin.pro): đọc bàn phím, in màn hình, không có `freopen`. Khi đề yêu cầu đọc/ghi file, thêm hai dòng `freopen` (C++) hoặc đổi `sys.stdin`/`sys.stdout` (Python) như hướng dẫn ở [Phần 1 – Bài 1](phan-1-kien-thuc/cpp/01-cau-truc-chuong-trinh-va-nhap-xuat.md).
Lời giải mẫu của Phần 3 hiện viết bằng C++; người học Python dùng phần hướng giải trong từng dạng và tự đối chiếu với các file test trong `loi-giai/<MA_BAI>/tests/`.
Ngoài test ví dụ của đề, các lời giải khó (MUAHANG, TROCHOI1, TROCHOI3, TONGLN1, IMPPOS, PHUONGTRINH, TPS, TL, DCB, ITABLE1, TICHNN, CAPSO2, CX) đã được **đối chiếu với lời giải vét cạn** trên hàng trăm test ngẫu nhiên.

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
| 12 | Thi thử: mỗi buổi 1 đề trọn vẹn 150 phút (2025 → 2022, [Phần 4](phan-4-de-thi/README.md)), chấm bằng `make cham` | |

## Nguồn tham khảo
- *Cẩm nang thuật toán* – nội dung Phần 2 (được tác giả cho phép sao chép).
- *Bộ đề thi HSG môn Tin học cấp THCS thành phố Hà Nội* – chuyentin.pro – nguồn đề Phần 3 (ảnh đề trong `de-goc/` chỉ dùng học tập cá nhân, giữ repo ở chế độ private).
