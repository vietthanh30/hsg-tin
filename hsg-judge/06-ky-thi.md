# 6. Kỳ thi

## 6.1. Thể thức chấm DMOJ hỗ trợ

| Thể thức | Cách tính | Dùng cho |
|---|---|---|
| **IOI** (`ioi`, `new_ioi`) | Điểm từng bài = điểm cao nhất trong các lần nộp; `new_ioi` hỗ trợ subtask, ẩn điểm subtask đến hết giờ | **Thi HSG, tuyển sinh 10** (giống Themis: tổng điểm các bài) |
| Default | Điểm cao nhất mỗi bài, hoà thì so thời gian | Luyện tập |
| ICPC (`icpc`) | Số bài AC, rồi thời gian phạt (20 phút/lần sai) | Thi đội, giao lưu |
| AtCoder (`atcoder`) | Điểm, rồi thời gian, phạt lần sai | Thi ngắn |
| ECOO (`ecoo`) | Điểm + thưởng lần đầu AC | Ít dùng |

Với kỳ thi mô phỏng HSG: chọn **IOI**, bật **chấm từng phần** ở các bài, **ẩn kết quả chi tiết trong giờ thi** nếu muốn giống thi thật (thí sinh chỉ biết đã nộp; hoặc chỉ cho xem kết quả test ví dụ).

## 6.2. Tạo kỳ thi

`/admin/` → **Contests** → **Add**:

| Trường | Ví dụ |
|---|---|
| Mã | `hsg9-2025-2026` |
| Tên | Thi thử HSG lớp 9 Hà Nội 2025–2026 |
| Thời gian bắt đầu / kết thúc | 05/12/2026 08:00 → 10:30 (giờ Việt Nam) |
| Thời lượng mỗi người (time limit) | trống = thi cùng giờ; đặt 2:30 = **thi tự do trong khung thời gian**, mỗi người 150 phút kể từ lúc bấm "Vào thi" |
| Bài và điểm | CHOXUAN 5 · CANBANG 5 · KHOANGCACH 4 · XOADOAN 3 · BANSUNG 3 (nhân 20 nếu muốn thang 100) |
| Thể thức | IOI |
| Công khai / riêng tư | Riêng tư, giới hạn cho **Tổ chức** (lớp) hoặc danh sách tài khoản |
| Mã truy cập (access code) | tuỳ chọn, phát lúc vào phòng thi |
| Đóng băng bảng xếp hạng | 30 phút cuối |
| Bài chỉ hiện trong kỳ thi | bật cho đề mới chưa công khai |
| Rating | bật nếu muốn tính rating |

Sau kỳ thi: **mở bài** (công khai) để luyện tập, mở **lời giải** (editorial), xuất bảng điểm (CSV) gửi giáo viên.

## 6.3. Nạp 20 đề Phần 4 thành kỳ thi luyện tập

`phan-4-de-thi/*.md` đã có danh sách bài và điểm từng đề. Mở rộng lệnh `import_hsg` (xem [05](05-de-bai-va-test.md#53-nhập-91-bài-có-sẵn-trong-repo)) với tuỳ chọn `--contests`:

- mỗi file đề → một Contest, mã = tên file (`hsg9-2025-2026`, `ts10-khtn-2026-2027`, …);
- thể thức IOI, **thời lượng 150 phút/người**, khung thời gian mở dài (cả năm) → học sinh tự chọn lúc thi ("kỳ thi ảo"/virtual);
- điểm theo bảng tổng quan của đề; đề không ghi điểm thì chia đều 100.

## 6.4. Lớp học và tổ chức

- Mỗi trường/lớp là một **Tổ chức** (Organization); giáo viên là quản trị tổ chức.
- Tổ chức có thể **riêng tư** (phải được duyệt mới vào), có kỳ thi riêng, bảng xếp hạng riêng.
- Tạo tài khoản hàng loạt cho học sinh: viết script `manage.py` đọc CSV (họ tên, lớp, tên đăng nhập) → tạo User + Profile, gán vào tổ chức, xuất mật khẩu ngẫu nhiên ra file để phát.

## 6.5. Kịch bản một buổi thi thật

| Thời điểm | Việc |
|---|---|
| T − 3 ngày | Tạo kỳ thi, thêm bài, **nộp lời giải mẫu** trong chế độ thử của ban tổ chức; kiểm tra điểm tối đa đúng |
| T − 1 ngày | Kiểm tra tài khoản thí sinh đăng nhập được; thử tải (mục 6.6); sao lưu CSDL |
| T − 30 phút | `/status/` đủ máy chấm; tạm dừng các tác vụ nặng (chấm lại hàng loạt); bật thêm judge nếu có máy dự phòng |
| Trong giờ thi | Theo dõi hàng đợi chấm (`/submissions/`), trả lời câu hỏi qua **Clarifications**; nếu một máy chấm lỗi: tắt nó, bài nộp tự chuyển cho máy khác |
| Hết giờ | Bỏ đóng băng, công bố bảng xếp hạng; xuất CSV; nếu phát hiện test sai: sửa test → **chấm lại cả bài trong kỳ thi** → công bố lại |
| Sau thi | Mở đề và lời giải; tổng kết lỗi thường gặp |

## 6.6. Thử tải trước kỳ thi

- Viết script (Python `requests` hoặc Locust) giả lập N tài khoản: đăng nhập, xem đề, nộp bài (cả AC lẫn TLE) trong 10 phút.
- Chỉ số cần đạt: trang đề mở < 1 s; bài nộp được chấm xong trong < 60 s ở lúc cao điểm; CPU site < 70 %.
- Nếu hàng đợi dài: thêm judge (mỗi judge 1 nhân), giảm số test lớn, hoặc tách máy chấm.
