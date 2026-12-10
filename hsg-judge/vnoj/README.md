# HSG Judge trên nền VNOJ – thiết kế và kế hoạch triển khai

Hệ thống chấm bài trực tuyến cho HSG Tin 9, xây bằng cách **clone VNOJ** ([VNOI-Admin/OJ](https://github.com/VNOI-Admin/OJ), bản tách từ DMOJ đang chạy [oj.vnoi.info](https://oj.vnoi.info)) vào một repo riêng tên **`hsg-judge-online`**, rồi tuỳ biến giao diện, tính năng cho học sinh và giáo viên.

## Vì sao chọn VNOJ

- Giao diện, thuật ngữ **tiếng Việt** có sẵn, cộng đồng VNOI dùng hằng ngày.
- Cùng lõi với DMOJ: định dạng test (`init.yml`), máy chấm, thể thức kỳ thi giống nhau, nên bộ test [`dmoj-test/`](../../dmoj-test/README.md) và phần lớn tài liệu [dmoj-setup](../dmoj-setup/README.md) dùng lại được.
- Mã nguồn mở **AGPL-3.0**: được sửa, được chạy, nhưng có nghĩa vụ công bố mã nguồn đã sửa (xem [01](01-thiet-ke-he-thong.md#17-giấy-phép-agpl-30)).

## Tài liệu

| File | Nội dung |
|---|---|
| [01-thiet-ke-he-thong.md](01-thiet-ke-he-thong.md) | Kiến trúc, thành phần, các môi trường (dev, staging, production), luồng dữ liệu, ranh giới tuỳ biến, giấy phép |
| [02-repo-hsg-judge-online.md](02-repo-hsg-judge-online.md) | Clone VNOJ thành repo `hsg-judge-online`: cách tạo repo, nhánh, submodule, cấu trúc thư mục, đồng bộ với VNOJ gốc |
| [03-cai-dat.md](03-cai-dat.md) | Cài đặt từ repo `hsg-judge-online` trên máy dev (Docker), Ubuntu 24.04 và Rocky / CentOS Stream 9; những chỗ khác DMOJ gốc |
| [04-phat-trien-va-trien-khai.md](04-phat-trien-va-trien-khai.md) | Quy trình sửa giao diện, thêm tính năng, kiểm thử, CI, đưa lên máy chủ, nạp dữ liệu bài |
| [05-cai-dat-centos-stream-9.md](05-cai-dat-centos-stream-9.md) | Sổ tay cài từng bước trên một máy CentOS Stream 9 (6 nhân, 16 GB, 320 GB): site, CSDL, 3 máy chấm, HTTP qua `IP:8088` (HTTPS khi có tên miền), SELinux, sao lưu |
| [06-cai-dat-ubuntu-24.04.md](06-cai-dat-ubuntu-24.04.md) | **Đã cài thử thật** trên Ubuntu 24.04 (10/12/2026): khác biệt so với 05, 6 lỗi gặp phải và cách sửa, nạp 94 bài, 117/118 AC |
| [tai-khoan/](tai-khoan/README.md) | Tạo tài khoản học sinh theo lớp từ danh sách họ tên (không cần email) |
| [tai-lieu/](tai-lieu/huong-dan-giao-vien-them-bai.pdf) | **Hướng dẫn giáo viên** thêm bài và bộ test trên web, có ảnh chụp giao diện tiếng Việt ([Word](tai-lieu/huong-dan-giao-vien-them-bai.docx) · [PDF](tai-lieu/huong-dan-giao-vien-them-bai.pdf)) |

Phần dùng chung lấy từ [dmoj-setup](../dmoj-setup/README.md): phần cứng ([01](../dmoj-setup/01-kien-truc-va-phan-cung.md)), máy chấm ([03](../dmoj-setup/03-may-cham.md)), đề bài và test ([05](../dmoj-setup/05-de-bai-va-test.md)), kỳ thi ([06](../dmoj-setup/06-ky-thi.md)), vận hành và bảo mật ([07](../dmoj-setup/07-van-hanh-bao-mat.md)).

## Lộ trình

| Giai đoạn | Thời lượng | Việc chính | Kết quả |
|---|---|---|---|
| **0. Repo** | 1 ngày | Tạo repo `hsg-judge-online` từ VNOJ, đặt nhánh, remote `upstream`, ghi lại commit gốc ([02](02-repo-hsg-judge-online.md)) | Repo có mã nguồn VNOJ, chạy được `git submodule update` |
| **1. Máy dev** | 2–3 ngày | Dựng VNOJ trên laptop bằng Docker, nạp 5 bài thử từ `dmoj-test/` ([03](03-cai-dat.md#31-máy-dev-docker)) | Nộp bài và chấm được trên máy dev |
| **2. Máy chủ thử** | 3–5 ngày | Cài trên VPS Ubuntu 24.04 (hoặc Rocky 9) theo [03](03-cai-dat.md#32-máy-chủ-ubuntu-2404), HTTPS, 1–2 máy chấm | Truy cập qua tên miền, chấm AC bài mẫu |
| **3. Tuỳ biến mức 0–1** | 1 tuần | Tên, logo, màu, phông, trang giới thiệu ([04](04-phat-trien-va-trien-khai.md#42-đổi-giao-diện)) | Giao diện mang nhận diện HSG Judge |
| **4. Nạp dữ liệu** | 1–2 tuần | 94 bài từ `dmoj-test/`, đề Markdown, nhóm, dạng bài; 20 đề Phần 4 thành kỳ thi ([04](04-phat-trien-va-trien-khai.md#45-nạp-dữ-liệu-bài)) | Lời giải mẫu AC hết |
| **5. Chạy chính thức** | 2–3 ngày | Sao lưu, giám sát, tài khoản giáo viên, thi thử với một lớp | Hệ thống dùng thật |
| **6. Tính năng riêng** | theo học kỳ | App `hsg_extra`: danh sách bài theo 7 dạng, tài khoản hàng loạt, bài tập về nhà, … ([04](04-phat-trien-va-trien-khai.md#43-thêm-tính-năng)) | Theo nhu cầu giáo viên |

## Quyết định cần chốt

| # | Câu hỏi | Đề xuất |
|---|---|---|
| 1 | Repo `hsg-judge-online` công khai hay riêng tư? | **Đã chốt: riêng tư** ([vietthanh30/hsg-judge-online](https://github.com/vietthanh30/hsg-judge-online), tạo 06/12/2026 từ VNOJ commit `3b45773`). Khi mở site cho học sinh dùng thì phải cung cấp mã nguồn bản đang chạy theo AGPL-3.0 (xem [01](01-thiet-ke-he-thong.md#17-giấy-phép-agpl-30)); bí mật (mật khẩu, key) không bao giờ nằm trong repo |
| 2 | Tạo bằng nút Fork của GitHub hay repo mới rồi đẩy mã nguồn lên? | **Repo mới + remote `upstream`** (đổi được tên, mô tả, issue riêng; vẫn đồng bộ được với VNOJ). Xem [02](02-repo-hsg-judge-online.md#22-hai-cách-tạo-repo) |
| 3 | Có fork máy chấm không? | **Không** – dùng `VNOI-Admin/judge-server` nguyên bản; đã có sẵn `g++-themis`, `fpc-themis` |
| 4 | Hệ điều hành máy chủ | Ubuntu 24.04 LTS (Rocky 9 / CentOS Stream 9 nếu bắt buộc) |
