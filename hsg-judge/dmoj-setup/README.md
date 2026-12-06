# HSG Judge – kế hoạch triển khai hệ thống chấm bài trực tuyến

Kế hoạch dựng một hệ thống chấm bài trực tuyến (online judge) cho học sinh ôn thi HSG Tin 9, dựa trên mã nguồn mở **DMOJ**:

- giao diện **tiếng Việt**;
- tạo **bài tập (problem)**, **bộ test** và **kỳ thi (contest)** ngay trên web;
- chạy trên máy chủ Linux **Ubuntu** hoặc họ **CentOS** (CentOS Stream 9 / Rocky Linux 9 / AlmaLinux 9);
- tính năng tham khảo [Chuyên Tin Online Judge](https://oj.chuyentin.pro/) (CTOJ, cũng xây trên DMOJ);
- nạp sẵn 91 bài và gần 1.000 test có trong repo này (Phần 3, Phần 4).

## Tài liệu

| File | Nội dung |
|---|---|
| [01-kien-truc-va-phan-cung.md](01-kien-truc-va-phan-cung.md) | Các thành phần của DMOJ, sơ đồ triển khai, cấu hình máy chủ theo quy mô, chọn hệ điều hành |
| [02-cai-dat-site.md](02-cai-dat-site.md) | Cài site (web) DMOJ từng bước trên Ubuntu 24.04 và CentOS Stream 9 / Rocky 9 |
| [03-may-cham.md](03-may-cham.md) | Cài máy chấm (judge), ngôn ngữ lập trình, trình biên dịch kiểu Themis, nhiều máy chấm |
| [04-viet-hoa.md](04-viet-hoa.md) | Việt hoá giao diện, múi giờ, phông chữ, nội dung tiếng Việt |
| [05-de-bai-va-test.md](05-de-bai-va-test.md) | Tạo bài, định dạng bộ test (`init.yml`), subtask, đọc/ghi file `.INP/.OUT`, checker, nhập 91 bài từ repo |
| [06-ky-thi.md](06-ky-thi.md) | Tạo kỳ thi, các thể thức chấm (IOI, ICPC, …), kỳ thi riêng cho lớp, chạy một buổi thi thật |
| [07-van-hanh-bao-mat.md](07-van-hanh-bao-mat.md) | Tường lửa, HTTPS, sao lưu, giám sát, cập nhật, xử lý sự cố |
| [08-tinh-nang-tham-khao-ctoj.md](08-tinh-nang-tham-khao-ctoj.md) | Đối chiếu tính năng CTOJ với DMOJ gốc: cái gì có sẵn, cái gì phải tự làm |

## Lộ trình

| Giai đoạn | Thời lượng | Việc chính | Kết quả bàn giao |
|---|---|---|---|
| **0. Chuẩn bị** | 2–3 ngày | Chọn hệ điều hành, thuê/chuẩn bị máy chủ, tên miền, chọn bản DMOJ gốc hay VNOJ ([01](01-kien-truc-va-phan-cung.md), [04](04-viet-hoa.md)) | Máy chủ truy cập được bằng SSH, tên miền trỏ về máy chủ |
| **1. Dựng hệ thống thử** | 3–5 ngày | Cài site, CSDL, Redis, Celery, bridge, event server ([02](02-cai-dat-site.md)); cài 1 máy chấm ([03](03-may-cham.md)) | Nộp bài A+B bằng C++ và Python ra AC |
| **2. Việt hoá, cấu hình** | 3–5 ngày | Bật tiếng Việt, dịch phần còn thiếu, logo, trang chủ, ngôn ngữ C++/Python/Pascal, trình biên dịch kiểu Themis ([03](03-may-cham.md), [04](04-viet-hoa.md)) | Giao diện tiếng Việt đầy đủ; danh sách ngôn ngữ đúng như phòng thi |
| **3. Nạp dữ liệu** | 1–2 tuần | Viết script xuất bài từ repo, soạn đề dạng Markdown, nhập 91 bài, nhóm bài, dạng bài, điểm ([05](05-de-bai-va-test.md)) | 91 bài công khai, chạy lời giải mẫu ra AC hết |
| **4. Kỳ thi thử** | 1 tuần | Tạo 20 đề Phần 4 thành kỳ thi; thi thử với 1 lớp; đo tải ([06](06-ky-thi.md)) | Một buổi thi 150 phút chạy trơn tru, có bảng xếp hạng |
| **5. Đưa vào dùng** | 2–3 ngày | HTTPS, tường lửa, sao lưu tự động, giám sát, tài liệu cho giáo viên ([07](07-van-hanh-bao-mat.md)) | Hệ thống chạy chính thức, có quy trình sao lưu/khôi phục đã thử |
| **6. Mở rộng** | tuỳ chọn | Tổ chức/lớp học, bài tập về nhà, bài của ngày, wiki, … ([08](08-tinh-nang-tham-khao-ctoj.md)) | Theo nhu cầu |

Tổng thời gian tới giai đoạn 5: khoảng **4–6 tuần** cho một người làm bán thời gian.

## Quyết định cần chốt trước khi làm

| # | Câu hỏi | Đề xuất |
|---|---|---|
| 1 | Hệ điều hành | **Ubuntu 24.04 LTS** (tài liệu DMOJ viết cho Debian/Ubuntu, ít lỗi nhất). Nếu bắt buộc họ CentOS: **Rocky Linux 9 / AlmaLinux 9 / CentOS Stream 9**; **không** dùng CentOS 7/8 (đã hết hỗ trợ). |
| 2 | Bản phần mềm | **DMOJ gốc** ([DMOJ/online-judge](https://github.com/DMOJ/online-judge)) + bản dịch tiếng Việt có sẵn, bổ sung phần thiếu. Phương án khác: **VNOJ** ([VNOI-Admin/OJ](https://github.com/VNOI-Admin/OJ), bản DMOJ do VNOI phát triển, tiếng Việt đầy đủ). Xem [04](04-viet-hoa.md). |
| 3 | Quy mô | Bắt đầu: 1 máy chủ 4 vCPU / 8 GB RAM chạy cả site và 2–3 tiến trình chấm, đủ cho kỳ thi ~100 thí sinh. Xem [01](01-kien-truc-va-phan-cung.md). |
| 4 | Đề bài | Đề Phần 3 hiện là ảnh PNG; trên web nên chuyển sang **Markdown + công thức LaTeX** để tìm kiếm, phóng to, dịch được. Giai đoạn đầu có thể nhúng tạm ảnh. |
| 5 | Ai được tạo bài | Giáo viên = nhóm "Problem setter"; học sinh chỉ nộp bài. Kỳ thi lớp đặt trong **Tổ chức** (organization) riêng. |

## Bảng kiểm tra nghiệm thu

- [ ] Truy cập `https://<tên miền>` có HTTPS, giao diện tiếng Việt, giờ Việt Nam.
- [ ] Đăng ký tài khoản, đăng nhập, đổi mật khẩu, quên mật khẩu (gửi email) hoạt động.
- [ ] Trang `/status/` thấy đủ các máy chấm "Online"; `/runtimes/` liệt kê C++, Python, Pascal.
- [ ] Nộp lời giải mẫu của 91 bài: tất cả AC; nộp code sai: WA/TLE/RTE/MLE đúng loại lỗi.
- [ ] Bài đọc/ghi file `TENBAI.INP`/`TENBAI.OUT` chấm đúng (code có `freopen`).
- [ ] Bài có subtask chấm điểm từng nhóm test.
- [ ] Tạo kỳ thi IOI 150 phút, thí sinh vào thi, bảng xếp hạng cập nhật trực tiếp, đóng băng bảng xếp hạng được.
- [ ] Giáo viên (không phải admin) tự tạo bài, tải bộ test, tạo kỳ thi cho lớp.
- [ ] Sao lưu chạy hằng đêm; đã thử khôi phục sang máy khác thành công.
- [ ] Thử tải: 100 bài nộp trong 5 phút, thời gian chờ chấm < 1 phút.
