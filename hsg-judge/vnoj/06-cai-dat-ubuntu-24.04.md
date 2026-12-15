# 6. Cài trên Ubuntu 24.04 – bản đã chạy thử

Ngày 10/12/2026 đã cài thật `hsg-judge-online` lên một VPS **Ubuntu 24.04.5, x86_64, 4 nhân, 8 GB RAM, 157 GB đĩa** theo [05](05-cai-dat-centos-stream-9.md), đổi lệnh CentOS sang Ubuntu. Kết quả: site chạy HTTP ở `http://<IP>:8088`, giao diện tiếng Việt, 2 máy chấm trực tuyến, **nạp đủ 94 bài, 117/118 lời giải mẫu AC** (C++17 + Python 3), kết quả hiện trực tiếp qua event server, sao lưu đêm chạy được.

Phiên bản: site `3b45773` (VNOJ 25/11/2026), Django 4.2.30, Python 3.12.3, Node 22.24, MariaDB 10.11.14, Redis 7.0.15, nginx 1.24, judge-server VNOI `2375961` (`dmoj 4.1.0`), g++ 13.3, fpc 3.2.2.

Làm theo **05** từ đầu đến cuối, chỉ thay những chỗ dưới đây. Các lỗi gặp khi cài đã sửa thẳng vào 05.

## 6.1. Khác biệt Ubuntu so với CentOS (05)

| Bước | CentOS Stream 9 (05) | Ubuntu 24.04 (đã chạy) |
|---|---|---|
| 5.1 Cập nhật | `dnf -y update` | `apt-get update && apt-get -y upgrade`; có `/var/run/reboot-required` thì reboot |
| 5.1 Kho gói | EPEL + CRB | Không cần |
| 5.1 Tường lửa | firewalld | `ufw allow OpenSSH && ufw allow 8088/tcp && ufw --force enable` (**mở SSH trước** khi bật) |
| 5.1 SELinux | Enforcing, `semanage` | Không có – **bỏ toàn bộ lệnh `semanage`, `setsebool`, `restorecon`** |
| 5.2 Gói | `dnf install …` | `apt-get install -y build-essential git python3 python3-venv python3-dev libxml2-dev libxslt1-dev zlib1g-dev libmysqlclient-dev pkg-config mariadb-server redis-server nginx rsync curl gettext` |
| 5.2 Python | `python3.12` (gói riêng) | `python3` hệ thống **là 3.12** – dùng `python3 -m venv`, cài `requirements.txt` không lỗi (không cần lùi 3.11) |
| 5.2 Node | `dnf module install nodejs:22` | NodeSource: `curl -fsSL https://deb.nodesource.com/setup_22.x \| bash - && apt-get install -y nodejs` |
| 5.3 Cấu hình MariaDB | `/etc/my.cnf.d/hsgj.cnf` | `/etc/mysql/mariadb.conf.d/60-hsgj.cnf` |
| 5.3 Bảo mật MariaDB | `mysql_secure_installation` | root đăng nhập bằng unix socket; thay bằng: `mariadb -u root -e "DELETE FROM mysql.global_priv WHERE User=''; DROP DATABASE IF EXISTS test; FLUSH PRIVILEGES;"` |
| 5.3 Bảng múi giờ | `mysql_tzinfo_to_sql` | `mariadb-tzinfo-to-sql /usr/share/zoneinfo \| mariadb -u root mysql` |
| 5.3 Redis | dịch vụ `redis`, `/etc/redis/redis.conf` | dịch vụ **`redis-server`**, cùng file cấu hình |
| 5.7 Nhóm của nginx | `nginx` | **`www-data`**: `chown-socket = hsgj:www-data`, `SupplementaryGroups=www-data` |
| 5.7 Tên dịch vụ trong `After=` | `redis.service` | `redis-server.service` |
| 5.8 File nginx | `/etc/nginx/conf.d/hsgj.conf` | `/etc/nginx/sites-available/hsgj` + `ln -s` sang `sites-enabled/`; xoá `sites-enabled/default` nếu không dùng cổng 80 |
| 5.8 Thư mục home | – | `useradd -m` trên 24.04 tạo home quyền **750** → `chmod 711 /srv/hsgj` để nginx (`www-data`) đọc được `/srv/hsgj/static` |
| 5.9 Gói máy chấm | `gcc-c++ fpc libseccomp-devel` | `g++ fp-compiler python3 libseccomp-dev` |
| 5.9 Người dùng `judge` | `-s /sbin/nologin` | `-s /usr/sbin/nologin` |

## 6.2. Lỗi đã gặp và cách sửa (đã sửa vào 05)

| # | Triệu chứng | Nguyên nhân | Sửa |
|---|---|---|---|
| 1 | `hsgj-site` không lên; log `chown(): Operation not permitted` | uWSGI chạy bằng `hsgj` không đổi được nhóm socket sang `www-data`/`nginx` | Thêm `SupplementaryGroups=www-data` (CentOS: `nginx`) vào `hsgj-site.service` |
| 2 | Mọi trang **500**; log `EventPostingError: bad-command` | Event server của VNOJ không có lệnh `auth` mà `EVENT_DAEMON_KEY` kích hoạt | **Không đặt** `EVENT_DAEMON_KEY` |
| 3 | Mọi trang **500**; log uWSGI `settings are not configured` … `no python application found` | `uwsgi.ini` thiếu biến môi trường | Thêm `env = DJANGO_SETTINGS_MODULE=dmoj.settings` và `need-app = true` |
| 4 | Máy chấm không lên: bridge `Rejected old judge protocol (version 1)`, máy chấm `Authentication … failed` | Site VNOJ từ 09/2026 chỉ nhận giao thức máy chấm v2 | `judge.yml`: `judge_version: 2`, `problem_storage_globs: [{id: local, glob: /srv/hsgj/problems/*}]` |
| 5 | Cron sao lưu không được cài (crontab rỗng) | `(crontab -l \| grep -v …; echo …) \| crontab -` dừng trước `echo` khi `set -e` và chưa có crontab | Dùng `echo "0 2 * * * /srv/hsgj/backup.sh" \| crontab -u hsgj -`, kiểm tra `crontab -u hsgj -l` |
| 6 | Bản sao lưu CSDL quyền `664`, user `judge` (nhóm `hsgj`) đọc được | umask mặc định | `umask 077` trong `backup.sh`, `chmod 700 /srv/hsgj/backup` |
| 7 | `git fetch` trên máy chủ báo `Bad owner or permissions on /srv/hsgj/.ssh/config` | File tạo với quyền `664`; sau khi thêm user `judge` vào nhóm `hsgj`, ssh coi file nhóm ghi được là không an toàn | `chmod 600 ~/.ssh/config` (đã thêm vào 05 – mục 5.4) |

Không cần sửa: Python 3.12 với `requirements.txt` (lo ngại ở [03](03-cai-dat.md#32-máy-chủ-ubuntu-2404) không xảy ra); `runbridged`; event server với `websocket/config.js` dạng ES module; `dmoj-autoconf` tìm đủ C++/Python/Pascal.

## 6.3. Tài nguyên trên máy 4 nhân / 8 GB

- 2 máy chấm, `processes = 3` trong `uwsgi.ini`, `innodb_buffer_pool_size = 2G`, swap 4 GB.
- Sau khi cài và chấm thử: RAM dùng **1,4 GB / 7,8 GB**. Đủ cho lớp học; kỳ thi đông thì dùng máy 6 nhân/16 GB như 05.

## 6.4. Nạp bài

**Nạp cả 94 bài** (đã chạy 10/12/2026) bằng hai script trong [`nap-bai/`](nap-bai/) – bản tạm trước khi có lệnh `import_hsg`:

```bash
# Trên máy của bạn, ở gốc repo HSG
make dmoj                                                   # dmoj-test/ (94 bài)
python3 hsg-judge/vnoj/nap-bai/tao_goi.py /tmp/goi94         # bai.json + ảnh đề + lời giải mẫu
rsync -a --exclude README.md dmoj-test/ root@<IP>:/srv/hsgj/problems/
rsync -a /tmp/goi94/ hsg-judge/vnoj/nap-bai/nap_bai.py root@<IP>:/tmp/hsgj-nap94/

# Trên máy chủ
chown -R hsgj: /srv/hsgj/problems && chmod -R g+rX /srv/hsgj/problems
mkdir -p /srv/hsgj/media/de && cp /tmp/hsgj-nap94/de/*.png /srv/hsgj/media/de/ && chown -R hsgj: /srv/hsgj/media
chmod -R a+rX /tmp/hsgj-nap94
sudo -iu hsgj /srv/hsgj/venv/bin/python /tmp/hsgj-nap94/nap_bai.py /tmp/hsgj-nap94
```

- `tao_goi.py` đọc `phan-3-phan-dang-de/danh-sach-bai.md` (tên, kỳ thi, dạng, độ khó) và `phan-4-de-thi/de-kiem-tra-02.md`, chép ảnh đề và lời giải mẫu (kể cả DCC, TIMXAU lấy từ Phần 1).
- `nap_bai.py` tạo/cập nhật: **5 nhóm** (HSG lớp 9 TP Hà Nội 53 · Tuyển sinh 10 chuyên Tin 21 · Tin học trẻ bảng B 14 · HSG 9 Cầu Giấy 3 · Đề kiểm tra 3), **7 dạng** theo Phần 3; mỗi bài 1 s / 256 MB (Python 3 s), **100 điểm mỗi bài** (cần `DMOJ_PROBLEM_MAX_PROBLEM_POINTS = 100` trong `local_settings.py` – VNOJ mặc định tối đa 2), có điểm từng test (đúng k/n test được k/n × 100), công khai. Đề = ảnh gốc (`/media/de/<MA>.png`) + ghi chú *đọc stdin, ghi stdout*; 3 bài đề kiểm tra số 2 dùng đề chữ. Sau đó nộp mọi lời giải mẫu bằng `admin` và in kết quả.
- Cần `MEDIA_URL = '/media/'` trong `local_settings.py` (đã thêm vào 05).

Kết quả: **118 lời giải (94 C++, 24 Python) – 117 AC**, chấm xong trong ~3 phút với 2 máy chấm.

| Bài | Lần đầu (1 s) | Xử lý |
|---|---|---|
| ITABLE1 (C++) | TLE test 11 | Chạy ngoài 0,31 s nhưng trong máy chấm 1,02 s (sandbox làm chậm chương trình đọc/ghi nhiều) → **2 s** → AC |
| GROBOT (C++) | TLE test 10 | Code sách tự nó 2,66 s → **4 s** → AC |
| MUASACH1 (Python) | TLE test 8, 9 | Lời giải Python ~20 s/test – chậm do thuật toán/ngôn ngữ, giữ nguyên; bản C++ AC |

**Phần 2 – Cẩm nang thuật toán (nạp ngày 10/12/2026):** 64 bài thêm vào gói (`tao_goi.py` đọc `phan-2-thuat-toan/loi-giai/<MA>/de.md`, ảnh đề `p2-*.png`), nhóm "Cẩm nang thuật toán (Phần 2)", thêm 2 dạng *8. Vét cạn – quay lui*, *9. Cấu trúc dữ liệu*. Bốn bài BBAG, LIQLIS, NKPALIN, QBSTR có nhiều đáp án đúng – `init.yml` khai báo `checker: checker.py` (checker Python chạy trên máy chấm VNOI). Nộp riêng lời giải Phần 2: `nap_bai.py <gói> p2` → **128/128 AC** (64 C++ + 64 Python), ~2 phút. Site có **158 bài**.

Đề gốc không ghi giới hạn thời gian nên đặt 1 s; hai mức riêng ở trên nằm trong `GIOI_HAN` của `nap_bai.py`. Nên xem lại giới hạn từng bài khi gõ lại đề thành chữ.

## 6.5. Tên miền và HTTPS (14/12/2026)

Học sinh vào **https://problem.exambox.io** (bản ghi DNS A → IP máy chủ). Địa chỉ cũ `http://<IP>:8088` vẫn chạy song song.

1. Tường lửa: `ufw allow 80/tcp && ufw allow 443/tcp`; cài `certbot` (`apt install certbot`).
2. nginx: thêm file riêng `/etc/nginx/sites-available/hsgj-domain` (bật bằng symlink trong `sites-enabled`), **không sửa** file `hsgj` cổng 8088:
   - cổng 80: `location /.well-known/acme-challenge/ { root /var/www/letsencrypt; }`, còn lại `return 301 https://$host$request_uri;`
   - cổng 443: `listen 443 ssl http2;` + `ssl_certificate /etc/letsencrypt/live/problem.exambox.io/fullchain.pem;` `ssl_certificate_key .../privkey.pem;`, các `location` (static, media, `/event/` websocket, `/channels/`, uwsgi) chép y như file `hsgj`. `uwsgi_params` của Ubuntu đã truyền `HTTPS` nên Django biết trang chạy https.
   - nginx 1.24 của Ubuntu 24.04 **chưa có** lệnh `http2 on;` (báo `unknown directive "http2"`) – dùng `listen 443 ssl http2;`.
3. Chứng chỉ: tạo file cổng 80 trước, `systemctl reload nginx`, rồi
   `certbot certonly --webroot -w /var/www/letsencrypt -d problem.exambox.io --non-interactive --agree-tos --register-unsafely-without-email`.
   Tự gia hạn bằng `certbot.timer`; hook `/etc/letsencrypt/renewal-hooks/deploy/reload-nginx.sh` nạp lại nginx sau khi gia hạn. Không đăng ký email nên Let's Encrypt không gửi thư nhắc hết hạn – kiểm tra bằng `certbot certificates`.
4. `local_settings.py` (rồi `systemctl restart hsgj-site`):
   ```python
   ALLOWED_HOSTS = ['<IP>', 'problem.exambox.io']
   CSRF_TRUSTED_ORIGINS = ['http://<IP>:8088', 'http://problem.exambox.io', 'https://problem.exambox.io']
   SITE_FULL_URL = 'https://problem.exambox.io'
   EVENT_DAEMON_GET = 'ws://<IP>:8088/event/'                 # trang mở bằng http (IP:8088)
   EVENT_DAEMON_GET_SSL = 'wss://problem.exambox.io/event/'   # trang mở bằng https – VNOJ tự chọn
   ```
   Thiếu `EVENT_DAEMON_GET_SSL` thì trang https gọi `ws://` → trình duyệt chặn (mixed content), kết quả chấm không tự cập nhật.

Đã kiểm tra: http → 301 https; trang chủ, trang bài, static 200; websocket `/event/` trả 101; đăng nhập qua https qua được CSRF; `IP:8088` vẫn 200. Chứng chỉ hết hạn 14/03/2027 (tự gia hạn trước 30 ngày). Bản cấu hình trước khi đổi: `/root/hsgj-cai-dat/sao-luu-<ngày giờ>/`.

**Sau khi cài (14/12/2026)** – ba chỗ VNOJ để mặc định, nên sửa ngay:
- **Trang "Thông tin" (`/about/`) báo 404**: mục menu *About* có sẵn nhưng trang là *flatpage* phải tự tạo. Đã tạo trang "Giới thiệu" (cách nộp bài, đọc stdin/ghi stdout, bảng kết quả AC/WA/TLE/MLE/OLE/RTE/IR/CE/IE kèm tên tiếng Anh và ý nghĩa; script `32-gioi-thieu-ten-tieng-anh.py`) – sửa ở `/admin/` → *Flat pages*. Cùng lúc đổi bản ghi *Site* id 1 từ `example.com` thành `problem.exambox.io` / `HSG Judge`. Script: `/root/hsgj-cai-dat/30-trang-gioi-thieu.py`.
- **Menu con của *Thông tin***: xoá *Custom Checkers* (`/custom_checkers/` 404) và *Github* (trỏ về repo VNOJ), giữ *Máy chấm* (`/status/`). Script: `31-don-menu.py`. Chân trang ghi nguồn VNOJ giữ nguyên (AGPL).
- **Giao diện ra tiếng Anh** trên máy có trình duyệt tiếng Anh: `LANGUAGE_CODE = 'vi'` chỉ là mặc định, `LocaleMiddleware` vẫn chọn theo `Accept-Language`/cookie. Thêm vào `local_settings.py`: `LANGUAGES = [('vi', 'Tiếng Việt')]` → luôn tiếng Việt.
- **Học sinh xem được mã nguồn của bạn khác** (mặc định VNOJ `DMOJ_SUBMISSION_SOURCE_VISIBILITY = 'all-solved'`: AC bài nào là xem được mọi bài nộp của bài đó). Ngày 15/12/2026 thêm vào `local_settings.py`: `DMOJ_SUBMISSION_SOURCE_VISIBILITY = 'only-own'` rồi `systemctl restart hsgj-site hsgj-celery` → học sinh chỉ xem bài nộp của chính mình; giáo viên vẫn xem tất cả nhờ quyền `view_all_submission` của nhóm *Giáo viên* (người quản lý bài, người tạo kỳ thi cũng xem được). Bài nào cần khác thì sửa *Submission source visibility* của bài đó trong `/admin/`. Bản cũ: `local_settings.py.bak-20261215`.

## 6.6. Nhật ký trên máy thử

Mọi lệnh đã chạy nằm trên máy chủ, thư mục `/root/hsgj-cai-dat/`: mỗi bước một file `NN-*.sh` (lệnh) và `NN-*.log` (kết quả), `README.txt` tóm tắt từng bước và lỗi; bí mật (mật khẩu CSDL, `SECRET_KEY`, mật khẩu `admin`) ở `/root/hsgj-secrets.env` (quyền 600) – không chép vào repo.

## 6.7. Chưa thử

- [ ] Nộp Pascal (`fpc` qua được self-test của `dmoj-autoconf`, chưa nộp bài thật).
- [ ] Bài có checker testlib (`testlib.h` đã ở `/usr/local/include`).
- [ ] Đăng nhập/đăng ký qua trình duyệt từ mạng học sinh; email quên mật khẩu (chưa cấu hình SMTP).
- [ ] Kỳ thi (20 đề Phần 4), bảng xếp hạng, `batchadduser`.
- [ ] Phần riêng CentOS: firewalld, SELinux.
