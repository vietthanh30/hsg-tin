# Tạo tài khoản học sinh theo lớp (không cần email)

Script [`tao_tai_khoan.py`](tao_tai_khoan.py): giáo viên chỉ cần **danh sách họ tên**; script tự sinh tên đăng nhập, mật khẩu, tạo lớp (tổ chức trên site) và gán học sinh vào lớp. Đã chạy thử trên máy Ubuntu ngày 10/12/2026 (lớp 9A thử, 7 học sinh, có 2 bạn trùng họ tên; đăng nhập bằng tài khoản vừa tạo được).

## Cách làm

1. Soạn `lop9a.txt`, mỗi dòng một họ tên (chép từ Excel cũng được; khoảng trắng thừa, dòng trống tự bỏ):
   ```
   Nguyễn Văn An
   Trần Thị Bình
   Phạm Thị Hồng Đào
   ```
   Hoặc file CSV có cột `ho_ten` và **tuỳ chọn cột `ten_dang_nhap`** để tự đặt tên đăng nhập (ví dụ khi có bạn trùng tên). Lưu từ Excel bằng *CSV UTF-8*; dấu phân cách `,` `;` hay tab đều được:
   ```
   ho_ten;ten_dang_nhap
   Nguyễn Minh Anh;anh_nm1
   Nguyễn Minh Anh;anh_nm2
   Trần Hoàng;
   ```
   Dòng để trống tên đăng nhập thì script tự sinh. Tên tự đặt chỉ gồm chữ không dấu, số, `_`, tối đa 30 ký tự, không trùng nhau và không trùng tài khoản của người khác – **script kiểm tra cả danh sách trước, có lỗi thì báo từng dòng và không tạo tài khoản nào**.
2. Chép lên máy chủ và chạy:
   ```bash
   scp lop9a.txt hsg-judge/vnoj/tai-khoan/tao_tai_khoan.py root@<IP>:/tmp/
   ssh root@<IP>
   chmod 644 /tmp/lop9a.txt /tmp/tao_tai_khoan.py
   sudo -iu hsgj bash -c 'cd /tmp && /srv/hsgj/venv/bin/python tao_tai_khoan.py lop9a.txt --lop 9A --ra /tmp/matkhau-9a.csv'
   ```
3. Lấy `matkhau-9a.csv` về (`scp root@<IP>:/tmp/matkhau-9a.csv .`), mở bằng Excel, in/phát cho học sinh, rồi **xoá file trên máy chủ** (`rm /tmp/matkhau-9a.csv /tmp/lop9a.txt`).

Kết quả mẫu:

| stt | ho_ten | ten_dang_nhap | mat_khau |
|---|---|---|---|
| 1 | Nguyễn Văn An | `9a_annv` | `e5amkk5y` |
| 2 | Trần Thị Bình | `9a_binhtt` | `xs9mt23q` |
| 4 | Nguyễn Văn An | `9a_annv2` | `u5gvspvq` |
| 5 | Phạm Thị Hồng Đào | `9a_daopth` | `23etxhgc` |

## Quy tắc

- **Tên đăng nhập** = `<lớp>_<tên><chữ cái đầu của họ và đệm>`, không dấu, chữ thường: Nguyễn Văn An → `9a_annv`, Đỗ Minh → `9a_minhd`. Trùng thì thêm số: `9a_annv2`. Bỏ `--lop` thì không có tiền tố lớp và không gán lớp.
- **Mật khẩu**: 8 ký tự ngẫu nhiên, bỏ các ký tự dễ nhầm (`i l o 0 1`). Học sinh tự đổi trong trang cá nhân sau khi đăng nhập. Muốn cả lớp dùng chung một mật khẩu ban đầu: thêm `--mat-khau '<mật khẩu>'` (chỉ áp dụng cho tài khoản mới tạo).
- **Lớp**: `--lop 9A` tạo tổ chức "Lớp 9A" (đường dẫn `/organization/lop-9a`, không cho tự xin vào) nếu chưa có. Giáo viên xem danh sách lớp, xếp hạng trong lớp ở trang tổ chức; tạo kỳ thi riêng cho lớp bằng cách giới hạn kỳ thi theo tổ chức.
- **Nhóm tên tuỳ ý**: `--nhom "HSG Tin Phúc Thịnh"` gán vào tổ chức có đúng tên đó (đường dẫn `/organization/hsg-tin-phuc-thinh`), không thêm tiền tố vào tên đăng nhập – hợp khi tên đăng nhập đã tự đặt. Chạy lại với danh sách cũ + `--nhom` để đưa học sinh đã có vào nhóm (không đổi mật khẩu).
- **Chạy lại được**: thêm học sinh mới vào cuối danh sách rồi chạy lại – người đã có ghi `(đã có – không đổi)`, chỉ người mới được tạo và có mật khẩu. Hai bạn trùng họ tên: họ tên xuất hiện bao nhiêu lần thì có bấy nhiêu tài khoản.
- Không cần email. Học sinh quên mật khẩu → giáo viên đặt lại trong `/admin/` → Người dùng → chọn tài khoản → link đổi mật khẩu ở ô *Password*.

## Khác `batchadduser` có sẵn của VNOJ

`manage.py batchadduser in.csv out.csv` cần tự đặt cột `username` và không gán lớp; script này sinh tên đăng nhập từ họ tên, gán lớp và chạy lại an toàn. Sau này chuyển thành lệnh `manage.py tao_tai_khoan` trong app `hsg_extra` ([04](../04-phat-trien-va-trien-khai.md#43-thêm-tính-năng)).

Nên tắt tự đăng ký khi chỉ giáo viên tạo tài khoản: `REGISTRATION_OPEN = False` trong `local_settings.py`.

## Tài khoản giáo viên

Script [`tao_giao_vien.py`](tao_giao_vien.py) – giáo viên thêm/sửa bài, tạo kỳ thi, xem bài nộp và kết quả của học sinh, nhưng **không** có quyền quản trị hệ thống:

```bash
sudo -iu hsgj bash -c 'cd /tmp && /srv/hsgj/venv/bin/python tao_giao_vien.py gv_linhtl "Trần Thị Linh" --nhom "HSG Tin Phúc Thịnh"'
```

- Tạo/cập nhật **nhóm quyền "Giáo viên"** (53 quyền, liệt kê trong `QUYEN`): tạo bài, sửa mọi bài (kể cả 94 bài đã nạp) và bộ test, ẩn/hiện bài, lời giải; tạo và sửa mọi kỳ thi, xem kỳ thi ẩn; xem mọi bài nộp kèm mã nguồn, chấm lại. Sửa danh sách `QUYEN` rồi chạy lại là cập nhật cho mọi giáo viên.
- Tài khoản được vào `/admin/` (is_staff) nhưng **không** phải superuser: không xem/sửa được người dùng, máy chấm, ngôn ngữ, cấu hình site.
- `--nhom`: giáo viên là thành viên và **quản trị** nhóm học sinh đó (xem thành viên, xếp hạng nhóm, tạo kỳ thi/bài riêng cho nhóm từ trang nhóm).
- Mật khẩu 10 ký tự in ra màn hình khi tạo; chạy lại không đổi mật khẩu (thêm `--doi-mat-khau` để cấp mật khẩu mới). Muốn tự chọn mật khẩu: `--mat-khau '<mật khẩu>'` (áp dụng cả khi tài khoản đã có).

Đã kiểm tra trên máy thử (10/12/2026) bằng `gv_linhtl`: vào được trang tạo bài `/problems/create`, sửa bài và bộ test `/problem/<mã>/edit`, `/test_data`, tạo kỳ thi `/contests/new`, `/admin/` (thêm bài, thêm kỳ thi), mọi bài nộp và mã nguồn; bị chặn (403) ở `/admin/auth/user/`, `/admin/judge/judge/`. Tài khoản học sinh bị chặn ở các trang trên.
