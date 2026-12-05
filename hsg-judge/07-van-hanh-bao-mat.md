# 7. Vận hành và bảo mật

## 7.1. Bảo mật

| Việc | Ubuntu | Rocky / CentOS Stream 9 |
|---|---|---|
| Tường lửa | `ufw allow OpenSSH; ufw allow 'Nginx Full'; ufw enable` | `firewall-cmd --permanent --add-service={ssh,http,https}; firewall-cmd --reload` |
| SSH | Chỉ đăng nhập bằng key, tắt `PasswordAuthentication`, tắt root | như Ubuntu |
| Chống dò mật khẩu | `fail2ban` cho sshd và nginx | `fail2ban` (EPEL) |
| Cập nhật bảo mật | `unattended-upgrades` | `dnf-automatic` (chỉ bản vá bảo mật) |
| SELinux | – | Giữ **Enforcing** (xem [02](02-cai-dat-site.md#22-khác-biệt-trên-centos-stream-9--rocky-9--alma-9)) |

Riêng DMOJ:

- `DEBUG = False`, `SECRET_KEY` riêng, không đưa `local_settings.py` lên git.
- Các cổng nội bộ (9998, 9999, 15100–15102, 3306, 6379) **chỉ nghe 127.0.0.1** hoặc mạng riêng.
- Máy chấm chạy bằng người dùng không có quyền (`judge`), không có sudo; nếu tách máy thì máy chấm **không** chứa mật khẩu CSDL.
- Key của từng judge khác nhau, đổi ngay khi nghi lộ.
- Bật xác minh email khi đăng ký, giới hạn tần suất nộp bài (DMOJ có giới hạn số bài nộp đang chờ mỗi người), CAPTCHA cho đăng ký nếu bị spam (`reCAPTCHA` / `hCaptcha`).
- Phân quyền: nhóm **Giáo viên** được tạo/sửa bài và kỳ thi của mình; chỉ quản trị viên được sửa người dùng, ngôn ngữ, máy chấm.

## 7.2. Sao lưu

| Dữ liệu | Cách | Tần suất | Giữ |
|---|---|---|---|
| CSDL | `mariadb-dump --single-transaction --routines dmoj \| gzip > dmoj-$(date +%F).sql.gz` | hằng đêm | 14 bản ngày + 8 bản tuần |
| Dữ liệu bài `/srv/dmoj/problems` | `rsync` / `restic` / `borg` (chỉ chép phần thay đổi) | hằng đêm | như trên |
| File người dùng tải lên (ảnh đề, `media/`) | như dữ liệu bài | hằng đêm | |
| Cấu hình | `local_settings.py`, `uwsgi.ini`, supervisor, nginx, `judge*.yml` | khi thay đổi | git riêng (private) |

- Bản sao lưu phải nằm **ngoài máy chủ** (máy khác, object storage, Google Drive qua `rclone`), mã hoá nếu để trên dịch vụ ngoài.
- **Mỗi học kỳ thử khôi phục** sang một máy trống theo đúng tài liệu [02](02-cai-dat-site.md) để chắc bản sao lưu dùng được.

## 7.3. Giám sát

- `supervisorctl status` – tất cả dịch vụ RUNNING; viết script cron 5 phút/lần, dịch vụ nào chết thì gửi tin (Telegram/Zalo bot/email).
- Trang `/status/` của DMOJ – máy chấm online/offline.
- Theo dõi tài nguyên: **Netdata** hoặc **Prometheus + Grafana** (CPU, RAM, ổ đĩa, độ dài hàng đợi Redis).
- Kiểm tra trang còn sống từ bên ngoài: **Uptime Kuma** trên một máy khác.
- Log: `/var/log/supervisor/`, `/var/log/nginx/`; xoay vòng bằng `logrotate`.
- Cảnh báo ổ đĩa > 80 % (test lớn và bài nộp chiếm dung lượng dần).

## 7.4. Cập nhật

1. Đọc changelog DMOJ (site và judge-server).
2. Sao lưu CSDL + dữ liệu bài.
3. Thử cập nhật trên **máy thử** (staging, có thể là máy ảo nhỏ) với bản sao CSDL.
4. Trên máy chính, ngoài giờ thi:
   ```bash
   cd /srv/dmoj/site && git pull && git submodule update --init --recursive
   . ../venv/bin/activate && pip install -r requirements.txt
   ./make_style.sh && python manage.py collectstatic --noinput
   python manage.py compilemessages && python manage.py compilejsi18n
   python manage.py migrate
   sudo supervisorctl restart all
   ```
5. Gộp lại bản dịch tiếng Việt tự làm (xem [04](04-viet-hoa.md#43-bổ-sung-bản-dịch-còn-thiếu)), kiểm tra nhanh theo bảng nghiệm thu ở [README](README.md#bảng-kiểm-tra-nghiệm-thu).
6. **Không cập nhật** trong tuần có kỳ thi.

## 7.5. Xử lý sự cố thường gặp

| Hiện tượng | Nguyên nhân hay gặp | Cách xử lý |
|---|---|---|
| Bài nộp đứng ở "Đang chờ" (QU) | Không có judge online, hoặc judge không có dữ liệu bài | `/status/`; xem log judge; kiểm tra `problem_storage_globs`, đồng bộ dữ liệu bài |
| Kết quả không tự cập nhật, phải F5 | Event server chết hoặc nginx chưa chuyển tiếp WebSocket | `supervisorctl status wsevent`; kiểm tra khối `location /event/` |
| Lỗi 502 | uWSGI chết / socket sai quyền / (CentOS) SELinux chặn | log uWSGI; `ausearch -m avc` |
| Tiếng Việt thành `?` | CSDL không phải `utf8mb4` | sửa charset CSDL, bảng; nhập lại dữ liệu bị lỗi |
| Giờ kỳ thi lệch 7 tiếng | Thiếu bảng múi giờ MariaDB / sai `TIME_ZONE` | nạp `mariadb-tzinfo-to-sql`; kiểm tra múi giờ hồ sơ người dùng |
| IE (Internal Error) khi chấm | `init.yml` sai, thiếu file test, checker lỗi biên dịch | trang "Sửa dữ liệu test" báo lỗi; xem log judge |
| Thời gian chạy dao động, TLE oan | Máy chấm chung CPU với tiến trình khác, CPU loại burstable | giảm số judge/máy, dùng CPU riêng, đặt giới hạn thời gian rộng hơn đề 1,5–2 lần nếu máy chậm hơn máy thi |
