# EXE – BÀI TẬP TỰ LÀM

Thư mục để lưu bài tập tự làm: bài trong bộ đề Hà Nội (Phần 3), bài luyện trong Cẩm nang (Phần 2), bài tập Phần 1 hoặc bài từ nguồn khác.

## Cách lưu

Mỗi bài một thư mục, đặt tên theo **mã bài viết hoa**:

```
exe/
├── _mau.cpp                 khung bài thi (copy ra khi bắt đầu bài mới)
├── CATHINH/
│   ├── CATHINH.cpp          bài làm
│   ├── ghi-chu.md           (tùy chọn) ý tưởng, chỗ sai, subtask đạt được
│   └── tests/               (tùy chọn) test tự tạo: 01.inp, 01.out, ...
└── DNA/
    └── DNA.cpp
```

Bắt đầu bài mới:

```bash
make bai BAI=CATHINH      # tạo exe/CATHINH/CATHINH.cpp từ _mau.cpp
```

## Chấm bài

```bash
make cham BAI=CATHINH
```

Lệnh này biên dịch `exe/CATHINH/CATHINH.cpp` (file chạy được để trong `.build/exe/`, không làm bẩn thư mục) rồi chạy với:

1. test tự tạo trong `exe/CATHINH/tests/` (nếu có);
2. test của bài trong `phan-3-phan-dang-de/loi-giai/CATHINH/tests/` (cả 64 bài của Phần 3 đều có, kể cả bài chưa có lời giải mẫu).

Không có test nào thì chỉ kiểm tra biên dịch. Chạy tay: `.build/exe/CATHINH < input.txt`.

## Gợi ý

- Làm bài **trước** khi xem hướng giải ở Phần 3; viết vào `ghi-chu.md` đã đạt bao nhiêu subtask.
- Làm xong mới so với `phan-3-phan-dang-de/loi-giai/<MA_BAI>/` .
- Khung đọc bàn phím, in màn hình (giống các lời giải mẫu) để chấm được bằng `make cham`. Khi đi thi mà đề yêu cầu đọc/ghi file thì thêm hai dòng `freopen` ở đầu `main` (xem [Phần 1 – Bài 1](../phan-1-kien-thuc/cpp/01-cau-truc-chuong-trinh-va-nhap-xuat.md)).
