# Ôn thi Học sinh giỏi Tin học lớp 9 – Lập trình C++

Bộ tài liệu ôn thi HSG Tin học THCS (hướng tới kỳ thi HSG lớp 9 TP Hà Nội, Tin học trẻ, tuyển sinh 10 chuyên Tin), gồm **3 phần**:

| Phần | Nội dung | Vào học |
|---|---|---|
| **1. Kiến thức để thi** | Ngôn ngữ C++ + kỹ năng thi: nhập/xuất, tràn số, xâu, STL, độ phức tạp, chiến thuật subtask. Mỗi bài có lý thuyết, code mẫu, bài tập + lời giải | [phan-1-kien-thuc](phan-1-kien-thuc/README.md) |
| **2. Thuật toán tham khảo** | Toàn văn *Cẩm nang thuật toán* (14 chương, 65 bài luyện, code mẫu C++/Pascal) chép từ bản gốc + bản PDF đầy đủ: kỹ thuật nhập/xuất, số lớn, công thức toán, mảng đếm, đoạn con, bảng con, số học, tổ hợp, sắp xếp – TKNP, QHĐ, quay lui – chia để trị, stack/queue/deque, loang, CTDL nâng cao | [phan-2-thuat-toan](phan-2-thuat-toan/README.md) |
| **3. Phân dạng đề thi** | 65 bài của bộ đề Hà Nội (2015–2025) chia thành 11 dạng, hướng giải + subtask từng bài, **41 lời giải C++ đã kiểm thử** | [phan-3-phan-dang-de](phan-3-phan-dang-de/README.md) |

## Cấu trúc thư mục

```
.
├── phan-1-kien-thuc/          7 bài lý thuyết C++ + bài tập
├── phan-2-thuat-toan/         14 chương Cẩm nang thuật toán (markdown + hinh/ + thuat_toan_NQV.pdf)
├── phan-3-phan-dang-de/
│   ├── README.md              thống kê dạng, bản đồ vị trí bài theo năm, chiến lược
│   ├── danh-sach-bai.md       bảng tra 66 bài
│   ├── dang-01 … dang-11      từng dạng: đề đầy đủ (ảnh), dấu hiệu, kỹ thuật, hướng giải
│   ├── de-goc/<MA_BAI>.png    ảnh đề gốc trích từ PDF
│   └── loi-giai/<MA_BAI>/     <MA_BAI>.cpp + tests/*.inp, *.out
└── scripts/
    ├── test.sh                biên dịch và chấm các lời giải
    ├── check_md_code.sh       kiểm tra mọi code mẫu trong tài liệu biên dịch được
    ├── trich_de.py            trích ảnh đề từng bài từ file PDF bộ đề
    └── include/bits/stdc++.h  (chỉ để chạy trên macOS; Windows/MinGW đã có sẵn)
```

## Chạy thử

```bash
make test                 # chấm tất cả lời giải  (hoặc ./scripts/test.sh)
make test BAI=DAYDEN      # chấm một bài
make docs                 # kiểm tra code mẫu trong các file .md
```

Trích lại ảnh đề (ví dụ khi có bản PDF mới):

```bash
pip install pymupdf
python3 scripts/trich_de.py "Bo de Ha Noi debai.pdf" phan-3-phan-dang-de/de-goc
```

Mỗi lời giải đọc từ bàn phím, **hoặc** từ file `MA_BAI.INP` nếu file đó tồn tại (ghi ra `MA_BAI.OUT`) — đúng thể thức phòng thi.
Ngoài test ví dụ của đề, các lời giải khó (MUAHANG, TROCHOI1, TROCHOI3, TONGLN1, IMPPOS, PHUONGTRINH, TPS, TL, DCB, ITABLE1, TICHNN, CAPSO2, CX) đã được **đối chiếu với lời giải vét cạn** trên hàng trăm test ngẫu nhiên.

## Lộ trình gợi ý (12 tuần)

| Tuần | Học | Luyện đề (Phần 3) |
|---|---|---|
| 1–2 | Phần 1 (bài 1–7) | Dạng 1, 10 – mọi bài 1 của các năm |
| 3 | Chương I–IV | Dạng 3, 4 |
| 4 | Chương VII–VIII (số học, tổ hợp) | Dạng 2 |
| 5–6 | Chương V–VI (đoạn con, bảng con) | Dạng 7 |
| 7 | Chương IX (sort, tìm kiếm nhị phân) | Dạng 5, 6 |
| 8 | Chương XI–XIII (quay lui, stack/queue/deque, loang) | Dạng 9 |
| 9–10 | Chương X (quy hoạch động) | Dạng 8 |
| 11 | Chương XIV (CTDL nâng cao) | Dạng 11 (ưu tiên subtask) |
| 12 | Thi thử: mỗi buổi 1 đề trọn vẹn 150 phút (2025 → 2022), chấm bằng `test.sh` | |

## Nguồn tham khảo
- *Cẩm nang thuật toán* – nội dung Phần 2 (được tác giả cho phép sao chép).
- *Bộ đề thi HSG môn Tin học cấp THCS thành phố Hà Nội* – chuyentin.pro – nguồn đề Phần 3 (ảnh đề trong `de-goc/` chỉ dùng học tập cá nhân, giữ repo ở chế độ private).
