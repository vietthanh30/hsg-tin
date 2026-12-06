# 2. Cài đặt site DMOJ

Hướng dẫn chính thức: <https://docs.dmoj.ca/#/site/installation>. Phần dưới là các bước cụ thể cho hệ thống này; **đối chiếu với tài liệu chính thức** tại thời điểm cài, vì tên gói, phiên bản Python/Node có thể đổi.

Quy ước trong tài liệu:

| Ký hiệu | Giá trị ví dụ |
|---|---|
| Tên miền | `judge.example.vn` |
| Người dùng hệ thống chạy DMOJ | `dmoj` |
| Thư mục mã nguồn site | `/srv/dmoj/site` |
| Môi trường Python | `/srv/dmoj/venv` |
| Dữ liệu bài | `/srv/dmoj/problems` |
| File tĩnh | `/srv/dmoj/static` |

## 2.1. Ubuntu 24.04

### Bước 1. Gói hệ thống

```bash
sudo apt update && sudo apt upgrade -y
sudo apt install -y git gcc g++ make python3-dev python3-venv python3-pip \
    libxml2-dev libxslt1-dev zlib1g-dev gettext curl \
    mariadb-server libmysqlclient-dev pkg-config \
    redis-server nginx supervisor
# Node.js LTS (dùng để dựng CSS và chạy event server)
curl -fsSL https://deb.nodesource.com/setup_22.x | sudo bash -
sudo apt install -y nodejs
sudo npm install -g sass postcss-cli postcss autoprefixer
```

### Bước 2. Cơ sở dữ liệu

```bash
sudo mysql_secure_installation
sudo mariadb
```

```sql
CREATE DATABASE dmoj DEFAULT CHARACTER SET utf8mb4 DEFAULT COLLATE utf8mb4_unicode_ci;
CREATE USER 'dmoj'@'localhost' IDENTIFIED BY '<mật khẩu mạnh>';
GRANT ALL PRIVILEGES ON dmoj.* TO 'dmoj'@'localhost';
FLUSH PRIVILEGES;
```

Nạp bảng múi giờ (cần cho `Asia/Ho_Chi_Minh`):

```bash
mariadb-tzinfo-to-sql /usr/share/zoneinfo | sudo mariadb -u root mysql
```

> `utf8mb4` là bắt buộc để lưu tiếng Việt có dấu và emoji trong bình luận.

### Bước 3. Lấy mã nguồn và cài thư viện Python

```bash
sudo adduser --system --group --home /srv/dmoj dmoj
sudo -u dmoj -H bash
cd /srv/dmoj
git clone --recursive https://github.com/DMOJ/online-judge.git site
python3 -m venv venv && . venv/bin/activate
cd site
pip install -r requirements.txt
pip install mysqlclient uwsgi
sudo npm install -g qu ws simplewebsocket    # thư viện cho event server (websocket/daemon.js)
```

> Ghim phiên bản: sau khi chạy ổn, ghi lại commit (`git rev-parse HEAD`) vào sổ vận hành; chỉ cập nhật có kế hoạch (xem [07](07-van-hanh-bao-mat.md#74-cập-nhật)).

### Bước 4. `dmoj/local_settings.py`

Lấy mẫu từ tài liệu chính thức (`local_settings.py` mẫu), sửa các mục chính:

```python
SECRET_KEY = '<chuỗi ngẫu nhiên 50 ký tự>'
DEBUG = False
ALLOWED_HOSTS = ['judge.example.vn']
CSRF_TRUSTED_ORIGINS = ['https://judge.example.vn']

DATABASES = {
    'default': {
        'ENGINE': 'django.db.backends.mysql',
        'NAME': 'dmoj', 'USER': 'dmoj', 'PASSWORD': '<mật khẩu>',
        'HOST': '127.0.0.1',
        'OPTIONS': {'charset': 'utf8mb4', 'sql_mode': 'STRICT_TRANS_TABLES'},
    }
}

# Tiếng Việt, giờ Việt Nam (xem 04-viet-hoa.md)
LANGUAGE_CODE = 'vi'
TIME_ZONE = 'Asia/Ho_Chi_Minh'
DEFAULT_USER_TIME_ZONE = 'Asia/Ho_Chi_Minh'

SITE_NAME = 'HSGJ'
SITE_LONG_NAME = 'HSG Judge – Luyện thi HSG Tin học'
SITE_ADMIN_EMAIL = 'admin@example.vn'

STATIC_ROOT = '/srv/dmoj/static'
DMOJ_PROBLEM_DATA_ROOT = '/srv/dmoj/problems'

# Redis: cache + Celery
CACHES = {'default': {'BACKEND': 'django.core.cache.backends.redis.RedisCache',
                      'LOCATION': 'redis://127.0.0.1:6379/1'}}
CELERY_BROKER_URL = 'redis://127.0.0.1:6379/2'
CELERY_RESULT_BACKEND = 'redis://127.0.0.1:6379/2'

# Bridge
BRIDGED_JUDGE_ADDRESS = [('127.0.0.1', 9999)]   # phương án B: ('<IP mạng riêng>', 9999)
BRIDGED_DJANGO_ADDRESS = [('127.0.0.1', 9998)]

# Event server (kết quả chấm trực tiếp)
EVENT_DAEMON_USE = True
EVENT_DAEMON_POST = 'ws://127.0.0.1:15101/'
EVENT_DAEMON_GET = 'wss://judge.example.vn/event/'
EVENT_DAEMON_POLL = '/channels/'

# Email (quên mật khẩu, xác nhận đăng ký)
EMAIL_HOST = 'smtp.example.vn'; EMAIL_PORT = 587; EMAIL_USE_TLS = True
EMAIL_HOST_USER = '...'; EMAIL_HOST_PASSWORD = '...'
DEFAULT_FROM_EMAIL = 'HSG Judge <no-reply@example.vn>'
```

Tên các biến có thể thay đổi giữa các phiên bản DMOJ: luôn so với `dmoj/settings.py` của bản đang cài.

### Bước 5. Dựng giao diện và CSDL

```bash
./make_style.sh
python manage.py collectstatic --noinput
python manage.py compilemessages
python manage.py compilejsi18n
python manage.py migrate
python manage.py loaddata navbar
python manage.py loaddata language_small
python manage.py createsuperuser
```

Thử nhanh: `python manage.py runserver 0.0.0.0:8000` rồi mở trang (chỉ để thử, tắt ngay sau đó).

### Bước 6. Chạy các dịch vụ bằng supervisor

`/etc/supervisor/conf.d/dmoj.conf` (rút gọn; mẫu đầy đủ trong tài liệu DMOJ):

```ini
[program:site]
command=/srv/dmoj/venv/bin/uwsgi --ini /srv/dmoj/uwsgi.ini
directory=/srv/dmoj/site
user=dmoj
stopsignal=QUIT

[program:bridged]
command=/srv/dmoj/venv/bin/python manage.py runbridged
directory=/srv/dmoj/site
user=dmoj
stopsignal=INT

[program:celery]
command=/srv/dmoj/venv/bin/celery -A dmoj_celery worker
directory=/srv/dmoj/site
user=dmoj

[program:wsevent]
command=/usr/bin/node websocket/daemon.js
directory=/srv/dmoj/site
environment=NODE_PATH="/usr/lib/node_modules"
user=dmoj
```

`/srv/dmoj/uwsgi.ini`:

```ini
[uwsgi]
chdir = /srv/dmoj/site
pythonpath = /srv/dmoj/site
virtualenv = /srv/dmoj/venv
module = dmoj.wsgi
socket = /run/dmoj/site.sock
chmod-socket = 666
master = true
processes = 4          ; = số nhân CPU dành cho web
harakiri = 60
max-requests = 1000
```

```bash
sudo mkdir -p /run/dmoj && sudo chown dmoj: /run/dmoj
sudo supervisorctl reread && sudo supervisorctl update && sudo supervisorctl status
```

Cấu hình event server: chép `websocket/config.js.example` → `websocket/config.js`, đặt cổng 15100 (GET), 15101 (POST), 15102 (HTTP poll), chỉ nghe `127.0.0.1`.

### Bước 7. nginx

`/etc/nginx/sites-available/dmoj` (rút gọn):

```nginx
server {
    listen 80;
    server_name judge.example.vn;
    return 301 https://$host$request_uri;
}

server {
    listen 443 ssl http2;
    server_name judge.example.vn;
    # ssl_certificate ... do certbot điền

    client_max_body_size 200M;      # tải bộ test lớn qua trang quản trị
    charset utf-8;

    location /static { alias /srv/dmoj/static; expires 30d; gzip_static on; }
    location ~ ^/(martor|pdfcache|datacache)/ { root /srv/dmoj; internal; }

    location /event/ {
        proxy_pass http://127.0.0.1:15100/;
        proxy_http_version 1.1;
        proxy_set_header Upgrade $http_upgrade;
        proxy_set_header Connection "upgrade";
        proxy_read_timeout 86400;
    }
    location /channels/ { proxy_pass http://127.0.0.1:15102; proxy_read_timeout 120; }

    location / {
        include uwsgi_params;
        uwsgi_pass unix:///run/dmoj/site.sock;
        uwsgi_read_timeout 120;
    }
}
```

```bash
sudo ln -s /etc/nginx/sites-available/dmoj /etc/nginx/sites-enabled/
sudo nginx -t && sudo systemctl reload nginx
sudo apt install -y certbot python3-certbot-nginx
sudo certbot --nginx -d judge.example.vn
```

### Bước 8. Kiểm tra

- [ ] `supervisorctl status`: site, bridged, celery, wsevent đều `RUNNING`.
- [ ] Đăng nhập `/admin/` bằng tài khoản superuser.
- [ ] Trang chủ, `/problems/`, `/contests/` mở được, chữ tiếng Việt hiển thị đúng.
- [ ] Sau khi cài máy chấm ([03](03-may-cham.md)): `/status/` thấy judge Online.

## 2.2. Khác biệt trên CentOS Stream 9 / Rocky 9 / Alma 9

| Việc | Ubuntu | Rocky / Alma / CentOS Stream 9 |
|---|---|---|
| Kho gói thêm | – | `sudo dnf install -y epel-release && sudo dnf config-manager --set-enabled crb` |
| Gói biên dịch | `build-essential`, `python3-dev` | `sudo dnf groupinstall -y "Development Tools"`; `python3.11 python3.11-devel` |
| Thư viện | `libxml2-dev libxslt1-dev zlib1g-dev libmysqlclient-dev` | `libxml2-devel libxslt-devel zlib-devel mariadb-connector-c-devel pkgconf` |
| CSDL | `mariadb-server` | `mariadb-server` (rồi `systemctl enable --now mariadb`) |
| Redis | `redis-server` | `redis` (Rocky 9) hoặc `valkey`; `systemctl enable --now redis` |
| Node.js | NodeSource | `sudo dnf module install -y nodejs:22` hoặc NodeSource bản RPM |
| supervisor | `supervisor` | `supervisor` từ EPEL, file cấu hình `/etc/supervisord.d/*.ini`; hoặc viết **systemd unit** thay cho supervisor |
| nginx | `sites-available/` | `/etc/nginx/conf.d/dmoj.conf` |
| Tường lửa | `ufw` | `firewalld`: `firewall-cmd --permanent --add-service={http,https} && firewall-cmd --reload` |
| SELinux | không có | **Bật mặc định**: cho nginx kết nối socket/cổng nội bộ: `setsebool -P httpd_can_network_connect 1`; gán nhãn thư mục tĩnh: `semanage fcontext -a -t httpd_sys_content_t "/srv/dmoj/static(/.*)?" && restorecon -Rv /srv/dmoj/static`; socket uWSGI đặt trong `/run/dmoj` cần nhãn `httpd_var_run_t` |
| Python | 3.12 có sẵn | Dùng `python3.11 -m venv` (hoặc 3.12 nếu có) – kiểm tra phiên bản DMOJ yêu cầu |

Các bước còn lại (lấy mã nguồn, `local_settings.py`, `migrate`, …) giống hệt Ubuntu.

Nếu gặp lỗi khó với SELinux: **không tắt SELinux**; xem log `ausearch -m avc -ts recent`, dùng `audit2allow` tạo chính sách tối thiểu.

## 2.3. Phương án cài bằng Docker

Repo cộng đồng [Ninjaclasher/dmoj-docker](https://github.com/Ninjaclasher/dmoj-docker) (và các bản tương tự) đóng gói site + MariaDB + Redis + nginx bằng `docker compose`.

- Ưu: cài nhanh, giống nhau trên Ubuntu và Rocky, dễ chuyển máy.
- Nhược: khó sửa mã nguồn/việt hoá hơn, cần hiểu Docker để sao lưu volume.

Đề xuất: **máy chủ chính cài trực tiếp** (theo 2.1) để dễ tuỳ biến; **máy chấm có thể dùng Docker** (xem [03](03-may-cham.md)).
