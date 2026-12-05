# 8. Đối chiếu tính năng với Chuyên Tin Online Judge

[oj.chuyentin.pro](https://oj.chuyentin.pro/) (CTOJ) chạy trên DMOJ (chân trang ghi "powered by DMOJ"), có thêm nhiều tính năng riêng. Bảng dưới ghi những gì quan sát được trên trang (tháng 12/2026) và mức độ có sẵn trong DMOJ gốc.

Ký hiệu: ✅ có sẵn trong DMOJ · 🔧 có sẵn, cần cấu hình/việt hoá · 🛠️ phải tự phát triển · ⏭️ không cần cho mục tiêu HSG

## 8.1. Bài tập

| Tính năng CTOJ | DMOJ gốc | Kế hoạch |
|---|---|---|
| Danh sách bài có lọc theo **Nhóm**, **Dạng bài**, **khoảng điểm**, **có lời giải** | ✅ (problem group, problem types, points, editorial) | 🔧 Tạo nhóm và dạng như [05](05-de-bai-va-test.md#nhóm-và-dạng-bài-đề-xuất) |
| Cột Mã, Tên, Nhóm, **Độ khó**, Điểm, % AC, số AC | ✅ (trừ "độ khó" riêng) | Dùng **Điểm** làm độ khó; nếu cần cột riêng: 🛠️ thêm trường |
| Nút **bài ngẫu nhiên** | ✅ | – |
| **Danh sách bài** (bộ sưu tập bài theo chủ đề, `/problem-list/`) | 🛠️ | Giai đoạn 6: tạo model "Danh sách bài" (tên, mô tả, thứ tự bài) – dùng cho 7 dạng của Phần 3 |
| **Bài tập của ngày** | 🛠️ | Giai đoạn 6: lệnh cron chọn ngẫu nhiên 1 bài/ngày, hiện ở trang chủ |
| Lời giải (editorial) | ✅ | Nhập từ `dang-0*.md` |
| Đề PDF | ✅ (cần pdfoid) | Tuỳ chọn |

## 8.2. Kỳ thi

| Tính năng CTOJ | DMOJ gốc | Kế hoạch |
|---|---|---|
| Thể thức ICPC / IOI | ✅ | – |
| Thể thức **USACO** | 🛠️ (định dạng chấm tự viết, DMOJ cho phép thêm contest format) | ⏭️ |
| Tab Nổi bật / Đang tham gia / Đang diễn ra / Sắp diễn ra / Đã kết thúc | ✅ (phần lớn) | – |
| **Kho đề** (kỳ thi cũ dùng để luyện) | ✅ (kỳ thi khung thời gian dài + thời lượng mỗi người) | Dùng cho 20 đề Phần 4 ([06](06-ky-thi.md#63-nạp-20-đề-phần-4-thành-kỳ-thi-luyện-tập)) |
| Lọc theo thời lượng, có rating, luyện tập | Một phần | 🛠️ nhỏ nếu cần |
| Lịch kỳ thi (calendar) | ✅ | – |
| **Kỳ thi tức thì** (tự tạo kỳ thi luyện tập từ bài chọn sẵn) | 🛠️ | Giai đoạn 6 |
| **Kỳ thi trả phí** | 🛠️ (cần cổng thanh toán) | ⏭️ |
| Rating | ✅ | Bật cho kỳ thi định kỳ |

## 8.3. Người dùng, tổ chức, cộng đồng

| Tính năng CTOJ | DMOJ gốc | Kế hoạch |
|---|---|---|
| Tổ chức (trường), thành viên, quản trị tổ chức | ✅ | [06](06-ky-thi.md#64-lớp-học-và-tổ-chức) |
| **Gói tổ chức** (Free, Starter, Growth, Institution) | 🛠️ | ⏭️ |
| **Bài tập về nhà có hạn nộp**, theo dõi tiến độ học sinh | 🛠️ (dùng tạm kỳ thi riêng của tổ chức có hạn kết thúc) | Giai đoạn 6 nếu giáo viên cần |
| Bảng xếp hạng thành viên (theo điểm, rating) | ✅ | CTOJ có thêm nhiều loại xếp hạng riêng: ⏭️ |
| Blog / tin tức, bình luận | ✅ | Đăng thông báo kỳ thi |
| **Ticket** báo lỗi | ✅ | – |
| **Wiki** có minh hoạ động | 🛠️ | Thay bằng Flat pages / bài blog; có thể link sang tài liệu Phần 1–2 của repo |
| **Trắc nghiệm** (quiz) | 🛠️ (lớn) | ⏭️ hoặc dùng Google Forms |
| Đăng nhập, đăng ký, quên mật khẩu | ✅ | Cấu hình email SMTP |

## 8.4. Máy chấm, ngôn ngữ, giao diện

| Tính năng CTOJ | DMOJ gốc | Kế hoạch |
|---|---|---|
| Trang **trạng thái máy chấm** `/status/`, **môi trường thực thi** `/runtimes/` | ✅ | – |
| 40+ ngôn ngữ | ✅ (ảnh judge tier 1–3) | Chỉ bật C++, Python, PyPy, Pascal, C |
| **g++-themis / fpc-themis** (`-DTHEMIS`, stack 63 MB, `-static`) | 🛠️ | [03](03-may-cham.md#trình-biên-dịch-kiểu-themis) – ưu tiên cao |
| Nộp **Output Only** (.zip), TEXT | Một phần | ⏭️ |
| **Scratch** (.sb3) | 🛠️ | ⏭️ |
| Nút **Chạy thử** với input tự nhập trên trang nộp bài | 🛠️ (DMOJ gốc chưa có; một số fork có) | Giai đoạn 6 – hữu ích cho học sinh mới |
| Nhiều máy chấm song song, kết quả từng test | ✅ | – |
| Song ngữ Việt / Anh | 🔧 | [04](04-viet-hoa.md) |
| Giao diện sáng / tối / theo hệ thống | ✅ (có giao diện tối) | – |
| Tuỳ chỉnh cỡ chữ, độ rộng, mật độ | 🛠️ | ⏭️ |
| Tìm kiếm nhanh (⌘K) | 🛠️ | ⏭️ |

## 8.5. Thứ tự ưu tiên phát triển thêm (giai đoạn 6)

1. Trình biên dịch kiểu **Themis** (C++ và Pascal) – học sinh luyện đúng môi trường thi.
2. **Danh sách bài** theo 7 dạng của Phần 3 – lộ trình luyện tập.
3. Tạo **tài khoản hàng loạt** cho lớp + **bài tập về nhà có hạn nộp**.
4. Nút **Chạy thử** với input tự nhập.
5. **Bài tập của ngày**, **kỳ thi tức thì**.

Mỗi tính năng tự phát triển làm trong **fork** của site (nhánh `hsg`), viết thành Django app riêng (`hsg_extra/`) để hạn chế xung đột khi cập nhật DMOJ.
