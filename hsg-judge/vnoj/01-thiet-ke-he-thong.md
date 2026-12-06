# 1. Thiết kế hệ thống

## 1.1. Mục tiêu

| Đối tượng | Cần làm được |
|---|---|
| Học sinh | Đọc đề tiếng Việt, nộp C++/Python/Pascal, xem kết quả từng test ngay, luyện theo 7 dạng, thi thử 150 phút |
| Giáo viên | Tạo bài, tải test, tạo kỳ thi cho lớp, xem tiến độ học sinh, xuất bảng điểm |
| Quản trị | Cài đặt, cập nhật, sao lưu, thêm máy chấm khi đông |

Yêu cầu phi chức năng: chấm ổn định (thời gian chạy dao động < 10 %), kỳ thi ~150 thí sinh không nghẽn, khôi phục được từ bản sao lưu trong < 2 giờ, cập nhật từ VNOJ gốc không phá phần tuỳ biến.

## 1.2. Thành phần

VNOJ giữ nguyên kiến trúc DMOJ ([dmoj-setup/01](../dmoj-setup/01-kien-truc-va-phan-cung.md#11-các-thành-phần-của-dmoj)), khác ở vài điểm:

| Thành phần | Trong VNOJ | Ghi chú |
|---|---|---|
| Site | Django **4.2** (`Django>=4.2,<5` trong `requirements.txt`) | Mã nguồn `hsg-judge-online` |
| Tài nguyên giao diện | 2 submodule: `resources/libs` → `DMOJ/site-assets`, `resources/vnoj` → `VNOI-Admin/vnoj-static` | Ảnh, logo, thư viện JS/CSS của VNOJ nằm trong submodule |
| Bridge | `dmoj_bridge_async.py` (bản bất đồng bộ) | Thay `runbridged` của DMOJ gốc – kiểm tra lệnh chạy cụ thể trong repo |
| Tác vụ nền | Celery (`dmoj_celery.py`) + Redis | |
| CSDL | MariaDB (VNOJ chỉ thử với MySQL/MariaDB) | `utf8mb4` |
| Cache | Redis (VNOJ khuyên đổi `CACHES` sang Redis/memcached để đồng bộ với máy chấm) | |
| Event server | Node.js, thư mục `websocket/` | |
| Máy chấm | [VNOI-Admin/judge-server](https://github.com/VNOI-Admin/judge-server) (fork của DMOJ judge-server) | Cần chép `testlib.h` vào thư mục include của g++ để chạy checker testlib |
| Thông báo | `DISCORD_WEBHOOK`, `SITE_FULL_URL` (tuỳ chọn) | Báo bình luận/ticket mới lên Discord; có thể đổi sang Telegram/Zalo bằng tính năng riêng |

## 1.3. Sơ đồ triển khai

```
                 GitHub: hsg-judge-online  (mã nguồn site + cấu hình mẫu + app hsg_extra)
                       │  git pull (theo thẻ phiên bản)
                       ▼
┌──────────────────── Máy chủ production (Ubuntu 24.04, 4 vCPU / 8 GB) ────────────────────┐
│ nginx :443 → uWSGI (Django VNOJ + hsg_extra)   MariaDB   Redis   Celery   event server    │
│ bridge (127.0.0.1)                                                                         │
│ judge01..03  (VNOI-Admin/judge-server)                                                     │
│ /srv/hsgj/problems  ← rsync từ repo HSG: dmoj-test/                                         │
└────────────────────────────────────────────────────────────────────────────────────────────┘
        ▲ bản sao lưu hằng đêm → lưu trữ ngoài (object storage / Google Drive)
```

Khi đông (> 150 thí sinh): tách máy chấm sang máy riêng như phương án B ở [dmoj-setup/01](../dmoj-setup/01-kien-truc-va-phan-cung.md#12-sơ-đồ-triển-khai).

## 1.4. Các môi trường

| Môi trường | Ở đâu | Dữ liệu | Mục đích |
|---|---|---|---|
| **dev** | Laptop, Docker ([vnoj-docker](https://github.com/VNOI-Admin/vnoj-docker)) hoặc máy ảo Ubuntu | 5–10 bài thử, tài khoản giả | Sửa giao diện, viết tính năng |
| **staging** | VPS nhỏ thuê theo giờ (bật khi cần) | Bản sao CSDL production (đã xoá email/mật khẩu) | Thử cập nhật VNOJ, thử bản phát hành trước khi lên thật |
| **production** | VPS chính (Linode Dedicated 8 GB, Singapore) | Thật | Học sinh, giáo viên dùng |

Mã nguồn chỉ đi một chiều: **dev → repo (`main`) → thẻ phiên bản → staging → production**. Không sửa code trực tiếp trên máy chủ.

## 1.5. Luồng dữ liệu bài

```
repo HSG (phan-3/4 .../tests)  ──make dmoj──>  dmoj-test/<ma>/{init.yml, <ma>.zip}
                                                     │ rsync
                                                     ▼
                                   /srv/hsgj/problems/<ma>/   (máy chấm đọc)
                                                     │
            lệnh import_hsg (app hsg_extra) ──> tạo Problem trong CSDL: tên, đề, nhóm, dạng, điểm, giới hạn
```

- Test gốc vẫn quản lý trong repo HSG (có lời giải mẫu và `make test`); site chỉ nhận bản xuất.
- Bài giáo viên tạo mới trên web nằm trong `problems/` của máy chủ và CSDL → nằm trong bản sao lưu, không quay ngược về repo HSG.

## 1.6. Ranh giới tuỳ biến

Để còn cập nhật được từ VNOJ gốc, mọi phần riêng gom vào ít chỗ:

| Phần riêng | Vị trí trong `hsg-judge-online` | Đụng tới file của VNOJ? |
|---|---|---|
| Cấu hình mẫu (nginx, uWSGI, supervisor, `local_settings.example.py`) | `deploy/` | Không |
| Màu, phông, logo | `resources/hsg/` + một dòng nạp style trong template gốc | Rất ít |
| Template sửa riêng | `templates/hsg/` + chỗ gọi `{% include %}` | Ít |
| Tính năng mới | app Django `hsg_extra/` (model, view, URL, template, lệnh `manage.py`) | Chỉ `INSTALLED_APPS`, `urls.py`, menu |
| Bản dịch bổ sung | `locale/vi/` | Có (gộp tay khi cập nhật) |
| Sửa lõi | Tránh; nếu bắt buộc thì đánh dấu `# HSG:` và cân nhắc gửi PR cho VNOI | Có |

## 1.7. Giấy phép AGPL-3.0

VNOJ và judge-server dùng **AGPL-3.0**. Hệ quả:

- Được dùng, sửa, chạy cho trường/lớp, kể cả thu phí.
- Nếu cho người khác dùng **bản đã sửa qua mạng** (học sinh truy cập web), phải **cung cấp mã nguồn bản đó** cho họ, cùng giấy phép AGPL-3.0.
- Repo `hsg-judge-online` hiện để **riêng tư** – không vi phạm khi còn ở giai đoạn phát triển, chưa ai ngoài nhóm dùng. Trước khi mở site cho học sinh, chọn một cách: (a) chuyển repo sang công khai, chân trang web có link "Mã nguồn"; hoặc (b) giữ riêng tư nhưng có trang/link cho người dùng tải mã nguồn đúng bản đang chạy (ví dụ file nén theo thẻ phát hành).
- Giữ nguyên file `LICENSE` và ghi công VNOJ/DMOJ.
- Mật khẩu, key, `local_settings.py` thật **không** thuộc mã nguồn phải công bố – để ngoài repo.
