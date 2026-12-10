# Bộ test theo định dạng DMOJ

Dữ liệu chấm của 158 bài (90 bài Phần 3 + EGGS, CDIV, GIFT, GAME của Phần 4 + 64 bài Phần 2) theo định dạng của máy chấm [DMOJ](https://docs.dmoj.ca/#/problem_format/problem_format), dùng cho hệ thống [hsg-judge](../hsg-judge/dmoj-setup/README.md).

Thư mục này **sinh tự động** từ test gốc trong `phan-3-phan-dang-de/loi-giai/<MA_BAI>/tests/`, `phan-4-de-thi/loi-giai/<MA_BAI>/tests/` và `phan-2-thuat-toan/loi-giai/<MA_BAI>/tests/` (test gốc giữ nguyên). Không sửa tay ở đây: sửa test gốc rồi chạy lại

```bash
make dmoj                          # tất cả bài
python3 scripts/xuat_dmoj.py VOTE  # một bài
```

## Cấu trúc

```
dmoj-test/
└── <ma_bai>/          mã bài viết thường (DMOJ chỉ nhận chữ thường và số)
    ├── init.yml       danh sách test, điểm, checker
    ├── checker.py     (BBAG, LIQLIS, NKPALIN, QBSTR) checker Python khi có nhiều đáp án đúng
```

**Chấm theo subtask:** bài có `loi-giai/<MA>/subtask.txt` (hiện có CDIV, GIFT, GAME) thì `init.yml` chia test thành nhóm (`batched`) – đúng hết các test trong nhóm mới được điểm nhóm. Mỗi dòng `subtask.txt`: `điểm | test | điều kiện`, ví dụ `40 | 01-11 14 | N ≤ 5000`. Bài không có file này: mỗi test 1 điểm.

```
    └── <ma_bai>.zip   01.inp, 01.out, 02.inp, 02.out, ...
```

`init.yml` mẫu:

```yaml
archive: vote.zip
checker: standard
test_cases:
  - {in: 01.inp, out: 01.out, points: 1}
  - {in: 02.inp, out: 02.out, points: 1}
```

- Mỗi test 1 điểm, chấm từng phần như Themis (bật "chấm từng phần" khi tạo bài trên site; DMOJ tự quy đổi ra điểm của bài).
- `checker: standard`: so sánh theo từ, bỏ qua khoảng trắng thừa.
- Đọc/ghi chuẩn (stdin/stdout), giống lời giải mẫu trong repo. Muốn chấm kiểu đọc/ghi file `TENBAI.INP`/`TENBAI.OUT` thì thêm khoá `file_io` (xem [hsg-judge/05](../hsg-judge/dmoj-setup/05-de-bai-va-test.md#đọcghi-file-tenbaiinp--tenbaiout)).
- Giới hạn thời gian, bộ nhớ không nằm trong `init.yml`: đặt trên trang sửa bài của site.

## Đưa lên máy chủ

```bash
rsync -a dmoj-test/ <máy chủ>:/srv/dmoj/problems/
```

Mỗi thư mục con thành `/srv/dmoj/problems/<ma_bai>/`; tạo bài trên site với **đúng mã** đó. Hoặc tải file `<ma_bai>.zip` qua trang "Sửa dữ liệu test" của bài.
