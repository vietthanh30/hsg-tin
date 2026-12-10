# Bài tập về nhà theo đợt (dùng kỳ thi VNOJ)

VNOJ không có mục "bài tập" riêng; một đợt bài tập = **kỳ thi** với:

| Thiết lập | Giá trị | Ý nghĩa |
|---|---|---|
| Thời gian bắt đầu / kết thúc | hôm nay → 23:59 thứ Sáu tuần sau | cửa sổ làm bài |
| Giới hạn thời gian (time limit) | **để trống** | học sinh vào làm lúc nào cũng được, bao lâu cũng được trong cửa sổ |
| Thể thức | **IOI (trước 2016)** (`ioi`) | mỗi bài lấy lần nộp cao nhất, không phạt thời gian. Bài đã khai báo subtask (CDIV, GIFT, GAME – xem [dmoj-test](../../../dmoj-test/README.md)) thì điểm mỗi lần nộp đã tính theo subtask. Chỉ chọn "IOI" (`ioi16`) khi **mọi** bài trong kỳ thi có subtask: thể thức đó cộng subtask tốt nhất từ nhiều lần nộp; bài không chia subtask sẽ chỉ được điểm của 1 test |
| Riêng tư theo tổ chức | bật, tổ chức = nhóm học sinh | chỉ nhóm thấy và tham gia; người ngoài nhận lỗi 403 |
| Tính rating | tắt | |
| Bài | chọn bài có sẵn, điểm tuỳ ý (ví dụ theo đề: 6/6/8) | |

Học sinh: **Các kỳ thi** → chọn đợt bài tập → **Tham gia** → làm bài trong kỳ thi. Giáo viên xem **Bảng xếp hạng** của kỳ thi: điểm từng bài, ai chưa nộp.

## Cách 1 – Script (một lệnh)

[`tao_bai_tap.py`](tao_bai_tap.py), chạy trên máy chủ:

```bash
sudo -iu hsgj bash -c 'cd /tmp && /srv/hsgj/venv/bin/python tao_bai_tap.py btt1 "Bài tập tuần 1 – Đề kiểm tra số 2" \
    --bai CDIV:6 GIFT:6 GAME:8 --den "2026-12-18 23:59" --nhom "HSG Tin Phúc Thịnh" --gv gv_linhtl'
```

Chạy lại cùng mã (`btt1`) để đổi hạn, thêm/bớt bài.

## Cách 2 – Giáo viên tự tạo trên web

1. Đăng nhập tài khoản giáo viên → `/admin/` → **Kỳ thi** → **Thêm**.
2. Điền: *Mã kỳ thi* (chữ thường, số, `_`, ví dụ `btt2`), *Tên*, *Thời gian bắt đầu*, *Thời gian kết thúc*; để trống *Giới hạn thời gian*; *Thể thức*: **IOI (trước 2016)**; bỏ chọn *Tính rating*; chọn *Hiển thị công khai*.
3. Mục tổ chức: bật *Riêng tư theo tổ chức*, chọn tổ chức **HSG Tin Phúc Thịnh**.
4. Mục bài: thêm từng bài (gõ mã bài), điểm, thứ tự; giữ *Partial* (có điểm từng test).
5. Lưu, mở `/contest/<mã>` kiểm tra.

## Đã thử trên máy thử (10/12/2026)

Đợt `btt1` (CDIV 6 đ, GIFT 6 đ, GAME 8 đ), 16:41 10/12 → 23:59 18/12/2026, nhóm HSG Tin Phúc Thịnh, giáo viên `gv_linhtl`:
khách chưa đăng nhập → 403, không thấy trong danh sách; học sinh trong nhóm thấy, **Tham gia**, nộp CDIV qua web → AC, bảng xếp hạng 6/6 điểm; giáo viên xem bảng xếp hạng. Bài nộp thử đã xoá sau khi kiểm tra.
