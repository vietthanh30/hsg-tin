# 5. Cài `hsg-judge-online` lên một máy CentOS Stream 9

Sổ tay cài đặt từng bước cho **một máy chủ chạy tất cả** (site + CSDL + máy chấm): CentOS Stream 9, **6 nhân CPU, 16 GB RAM, 320 GB đĩa**. Chạy **HTTP qua địa chỉ IP, cổng 8088** (chưa có tên miền): học sinh vào `http://<IP>:8088`. Thay `<IP>` bằng IP của máy (IP công khai, hoặc IP trong mạng trường nếu chỉ dùng nội bộ). Khi có tên miền, chuyển sang HTTPS theo [5.8.1](#581-khi-có-tên-miền-chuyển-sang-https). Lệnh chạy bằng tài khoản có `sudo`, trừ chỗ ghi `(hsgj)` – chạy bằng `sudo -iu hsgj`.

Đã đối chiếu với mã nguồn VNOJ (commit `3b45773`, 25/11/2026): CI của VNOJ dùng **Python 3.12** và **Node 20**; bridge chạy bằng `manage.py runbridged`; có sẵn lệnh `addjudge`, `create_problem`, `batchadduser`.

**Đã cài thử thật trên Ubuntu 24.04 (10/12/2026)** – các bước chung (mã nguồn, cấu hình, dịch vụ, máy chấm) đã sửa theo lỗi gặp phải, xem [06](06-cai-dat-ubuntu-24.04.md). Phần riêng CentOS (dnf, firewalld, SELinux) chưa chạy thử.

## 5.0. Phân bổ tài nguyên

| Thành phần | CPU | RAM | Ghi chú |
|---|---|---|---|
| nginx + uWSGI (site) | 2 nhân | ~2 GB | `processes = 4` |
| MariaDB | dùng chung | 4 GB | `innodb_buffer_pool_size = 4G` |
| Redis, Celery, bridge, event server | dùng chung | ~1 GB | |
| **3 máy chấm** `judge01..03` | 3 nhân (mỗi máy chấm 1 bài 1 lúc) | 3 × ~1 GB | giới hạn bộ nhớ bài thường 256 MB |
| Dự phòng / hệ điều hành | 1 nhân | ~4 GB | swap 4 GB |

Đĩa 320 GB: hệ điều hành + phần mềm ~20 GB, test 94 bài ~50 MB (giải nén ~0,5 GB), CSDL vài GB/năm, bản sao lưu tại chỗ giữ 14 ngày. Thừa nhiều – nếu được chia phân vùng thì để `/srv` và `/var/lib/mysql` trên phân vùng lớn.

Khi > 150 thí sinh thi cùng lúc: thêm máy chấm trên máy thứ hai ([dmoj-setup/01](../dmoj-setup/01-kien-truc-va-phan-cung.md#12-sơ-đồ-triển-khai)), không tăng số máy chấm trên máy này quá 4.

### 5.0.1. Máy đang chạy hệ thống khác: kiểm tra trước khi cài

Chạy trên máy chủ **trước bước 5.1**. Lệnh kiểm tra mọi cổng mà HSG Judge dùng và các phần mềm có thể đã được hệ thống kia cài:

```bash
sudo bash -c '
declare -A DUNG=(
  [8088]="nginx – trang web HSG Judge"
  [9998]="bridge – site gửi bài"
  [9999]="bridge – máy chấm kết nối"
  [15100]="event server – trình duyệt nhận kết quả"
  [15101]="event server – site đẩy sự kiện"
  [15102]="event server – long poll"
  [3306]="MariaDB"
  [6379]="Redis"
)
echo "== Cổng =="
for p in 8088 9998 9999 15100 15101 15102 3306 6379; do
  l=$(ss -Htlnp "sport = :$p")
  if [ -z "$l" ]; then
    printf "%-6s trống        %s\n" "$p" "${DUNG[$p]}"
  else
    ct=$(echo "$l" | grep -o "users:((\"[^\"]*\",pid=[0-9]*" | head -1 | sed "s/users:((\"//; s/\",pid=/ pid /")
    printf "%-6s ĐANG DÙNG    %s  <- %s\n" "$p" "${DUNG[$p]}" "${ct:-không rõ (container?)}"
  fi
done
echo; echo "== Cổng 80/443 (HSG Judge không dùng, chỉ để biết) =="
ss -Htlnp "( sport = :80 or sport = :443 )" | awk "{print \$4, \$6}"
echo; echo "== Gói đã cài =="
for g in mariadb-server mysql-server redis valkey nginx httpd docker-ce podman; do
  rpm -q "$g" >/dev/null 2>&1 && echo "có    $g $(rpm -q --qf "%{VERSION}" "$g")" || echo "chưa  $g"
done
echo; echo "== Container đang mở cổng =="
(command -v docker >/dev/null && docker ps --format "{{.Names}}  {{.Ports}}") 2>/dev/null
(command -v podman >/dev/null && podman ps --format "{{.Names}}  {{.Ports}}") 2>/dev/null
echo; echo "== Python / Node =="
command -v python3.12 && python3.12 --version; command -v node && node --version
echo; free -h | head -2; nproc
'
```

Đọc kết quả và xử lý:

| Thấy gì | Xử lý |
|---|---|
| **8088** đang dùng | Chọn cổng khác (ví dụ 8090), đổi ở: `listen` trong `hsgj.conf` (5.8), lệnh `firewall-cmd` (5.1), `semanage port` (5.8), `CSRF_TRUSTED_ORIGINS`, `SITE_FULL_URL`, `EVENT_DAEMON_GET` (5.5) |
| **9998 / 9999** đang dùng | Đổi trong `local_settings.py`: `BRIDGED_DJANGO_ADDRESS = [('127.0.0.1', 19998)]`, `BRIDGED_JUDGE_ADDRESS = [('127.0.0.1', 19999)]`; máy chấm thêm `-p 19999` vào lệnh `dmoj` (5.9) |
| **15100–15102** đang dùng | Đổi trong `websocket/config.js`, `EVENT_DAEMON_POST` (5.5) và hai `proxy_pass` `/event/`, `/channels/` (5.8), ví dụ dùng 16100–16102 |
| **3306** là MariaDB (gói `mariadb-server` đã có) | **Dùng chung**: bỏ `dnf install mariadb-server`, không chạy lại `mysql_secure_installation`; chỉ tạo CSDL + user `hsgj` (5.3). Thêm file `hsgj.cnf` chỉ khi không làm hỏng cấu hình đang có – hỏi người quản lý hệ thống kia, nhất là `innodb_buffer_pool_size` |
| **3306** là MySQL 8 (`mysql-server`) | **Không** cài `mariadb-server` (xung đột gói). Dùng MySQL 8 có sẵn: Django 4.2 hỗ trợ; CI của VNOJ cũng chạy MySQL 8.0. Tạo CSDL + user như 5.3 |
| **3306** là container | Cài MariaDB riêng trên cổng khác: `port = 3307` trong `hsgj.cnf`, `'PORT': '3307'` trong `DATABASES` |
| **6379** là Redis đang dùng | Dùng chung nhưng chọn số DB chưa ai dùng: `redis-cli INFO keyspace` → nếu thấy `db0`, `db1`… thì đặt `CACHES` = `redis://127.0.0.1:6379/10`, Celery = `/11`. Không sửa `maxmemory` của Redis chung |
| `nginx` đã cài | Chỉ thêm `/etc/nginx/conf.d/hsgj.conf`; `nginx -t` rồi `systemctl reload nginx` (không `restart`, không sửa `nginx.conf`) |
| `httpd` (Apache) đang giữ cổng 80 | nginx mới cài có sẵn khối `server { listen 80; … }` trong `/etc/nginx/nginx.conf` → nginx sẽ không khởi động được. Xoá/comment khối `server` mặc định đó trước khi `systemctl enable --now nginx` |
| RAM trống < 8 GB, hoặc hệ thống kia nặng | Chỉ chạy **2 máy chấm**, `processes = 2` trong `uwsgi.ini`, `innodb_buffer_pool_size = 2G` |
| Không có `python3.12` | Bình thường, cài ở 5.2 – không đụng `python3` hệ thống mà hệ thống kia có thể đang dùng |

Ngoài cổng, HSG Judge chỉ dùng tên riêng nên không đè lên hệ thống khác: người dùng `hsgj`, `judge`; thư mục `/srv/hsgj`, `/srv/judge`, `/run/hsgj`; dịch vụ `hsgj-*`. Kiểm tra nhanh: `id hsgj; id judge; ls -d /srv/hsgj /srv/judge; systemctl list-units 'hsgj-*'` – tất cả phải báo không tồn tại.

Chạy lại lệnh kiểm tra **sau khi cài xong**: các cổng 8088, 9998, 9999, 15100–15102 phải báo `ĐANG DÙNG` bởi `nginx`, `python`, `node` của HSG Judge.

## 5.1. Chuẩn bị hệ điều hành

```bash
sudo dnf -y update && sudo reboot
sudo hostnamectl set-hostname hsgj
sudo timedatectl set-timezone Asia/Ho_Chi_Minh
sudo systemctl enable --now chronyd

# Kho gói bổ sung
sudo dnf install -y epel-release
sudo dnf config-manager --set-enabled crb

# Swap 4 GB (nếu máy chưa có)
sudo fallocate -l 4G /swapfile && sudo chmod 600 /swapfile
sudo mkswap /swapfile && sudo swapon /swapfile
echo '/swapfile none swap defaults 0 0' | sudo tee -a /etc/fstab

# Người dùng chạy site, thư mục
sudo useradd -m -d /srv/hsgj -s /bin/bash hsgj
sudo mkdir -p /srv/hsgj/{problems,static,media,backup,logs}
sudo chown -R hsgj: /srv/hsgj

# Tường lửa: chỉ mở SSH và cổng web 8088
sudo systemctl enable --now firewalld
sudo firewall-cmd --permanent --add-service=ssh
sudo firewall-cmd --permanent --add-port=8088/tcp
sudo firewall-cmd --reload
```

- SSH: chỉ đăng nhập bằng key (`PasswordAuthentication no`, `PermitRootLogin no` trong `/etc/ssh/sshd_config`), rồi `systemctl restart sshd`.
- **SELinux giữ `Enforcing`** (`getenforce`). Các chỗ cần chỉnh có ở 5.8.
- Cập nhật bảo mật tự động: `sudo dnf install -y dnf-automatic`, đặt `upgrade_type = security` trong `/etc/dnf/automatic.conf`, `systemctl enable --now dnf-automatic.timer`.

## 5.2. Cài gói

```bash
sudo dnf groupinstall -y "Development Tools"
sudo dnf install -y git python3.12 python3.12-devel \
    libxml2-devel libxslt-devel zlib-devel mariadb-connector-c-devel pkgconf-pkg-config \
    mariadb-server redis nginx \
    policycoreutils-python-utils rsync tar
sudo dnf module install -y nodejs:22      # hoặc nodejs:20 – bản CI của VNOJ dùng
python3.12 --version && node --version && mariadb --version
```

Nếu `python3.12` chưa có trong kho (bản Stream cũ): `sudo dnf -y update` lên bản mới nhất; cách cuối cùng là `uv python install 3.12`.

## 5.3. MariaDB và Redis

`/etc/my.cnf.d/hsgj.cnf`:

```ini
[mysqld]
character-set-server = utf8mb4
collation-server     = utf8mb4_unicode_ci
innodb_buffer_pool_size = 4G
max_connections = 300
bind-address = 127.0.0.1
```

```bash
sudo systemctl enable --now mariadb
sudo mysql_secure_installation              # đặt mật khẩu root, xoá user ẩn danh, xoá DB test
mysql_tzinfo_to_sql /usr/share/zoneinfo | sudo mariadb -u root mysql   # bảng múi giờ cho Django

sudo mariadb -u root <<'SQL'
CREATE DATABASE hsgj DEFAULT CHARACTER SET utf8mb4 DEFAULT COLLATE utf8mb4_unicode_ci;
CREATE USER 'hsgj'@'localhost' IDENTIFIED BY '<mật khẩu CSDL>';
GRANT ALL PRIVILEGES ON hsgj.* TO 'hsgj'@'localhost';
SQL

# Redis chỉ nghe localhost (mặc định của gói), giới hạn bộ nhớ
echo -e 'maxmemory 512mb\nmaxmemory-policy allkeys-lru' | sudo tee -a /etc/redis/redis.conf
sudo systemctl enable --now redis
```

## 5.4. Lấy mã nguồn (repo riêng tư)

Repo `hsg-judge-online` để riêng tư nên máy chủ cần **deploy key** chỉ đọc:

```bash
# (hsgj)
ssh-keygen -t ed25519 -N '' -f ~/.ssh/hsgj_deploy -C hsgj-deploy
cat > ~/.ssh/config <<'EOF'
Host github.com
    IdentityFile ~/.ssh/hsgj_deploy
    IdentitiesOnly yes
EOF
chmod 600 ~/.ssh/config     # bắt buộc: sau khi thêm user judge vào nhóm hsgj, file nhóm ghi được bị ssh từ chối
cat ~/.ssh/hsgj_deploy.pub
```

Trên máy có `gh` (máy của bạn): `gh repo deploy-key add hsgj_deploy.pub -R vietthanh30/hsg-judge-online -t "may-chu-hsgj"` (không cho quyền ghi), hoặc GitHub → repo → Settings → Deploy keys.

```bash
# (hsgj)
cd /srv/hsgj
git clone git@github.com:vietthanh30/hsg-judge-online.git site
cd site
git checkout <thẻ phát hành>               # lần đầu chưa có thẻ thì dùng main
git submodule update --init --recursive    # 2 submodule công khai, tải qua https

python3.12 -m venv /srv/hsgj/venv
. /srv/hsgj/venv/bin/activate
pip install -U pip wheel
pip install -r requirements.txt
pip install -r additional_requirements.txt   # uwsgi, websocket-client, …
npm ci                                       # sass, postcss, ws cho event server
```

## 5.5. `dmoj/local_settings.py`

```bash
# (hsgj) tạo khoá bí mật
python -c "import secrets; print(secrets.token_urlsafe(50))"
```

`/srv/hsgj/site/dmoj/local_settings.py` (quyền `600`, **không** đưa vào git):

```python
SECRET_KEY = '<khoá vừa tạo>'
DEBUG = False
ALLOWED_HOSTS = ['<IP>']
CSRF_TRUSTED_ORIGINS = ['http://<IP>:8088']
SITE_FULL_URL = 'http://<IP>:8088'
SITE_NAME = 'HSGJ'
SITE_LONG_NAME = 'HSG Judge'

DATABASES = {
    'default': {
        'ENGINE': 'django.db.backends.mysql',
        'NAME': 'hsgj', 'USER': 'hsgj', 'PASSWORD': '<mật khẩu CSDL>',
        'HOST': '127.0.0.1',
        'OPTIONS': {'charset': 'utf8mb4', 'sql_mode': 'STRICT_TRANS_TABLES'},
    },
}

LANGUAGE_CODE = 'vi'
TIME_ZONE = 'Asia/Ho_Chi_Minh'
DEFAULT_USER_TIME_ZONE = 'Asia/Ho_Chi_Minh'

STATIC_ROOT = '/srv/hsgj/static'
MEDIA_ROOT = '/srv/hsgj/media'
MEDIA_URL = '/media/'          # VNOJ không đặt; thiếu thì link ảnh/tệp tải lên sai
COMPRESS_OUTPUT_DIR = 'cache'
STATICFILES_FINDERS += ('compressor.finders.CompressorFinder',)
DMOJ_PROBLEM_DATA_ROOT = '/srv/hsgj/problems'
DMOJ_PROBLEM_MAX_PROBLEM_POINTS = 100   # mỗi bài 100 điểm (VNOJ mặc định tối đa 2)

CACHES = {'default': {
    'BACKEND': 'django_redis.cache.RedisCache',
    'LOCATION': 'redis://127.0.0.1:6379/1',
}}
CELERY_BROKER_URL = 'redis://127.0.0.1:6379/2'
CELERY_RESULT_BACKEND = 'redis://127.0.0.1:6379/2'

BRIDGED_JUDGE_ADDRESS = [('127.0.0.1', 9999)]
BRIDGED_DJANGO_ADDRESS = [('127.0.0.1', 9998)]

EVENT_DAEMON_USE = True
EVENT_DAEMON_POST = 'ws://127.0.0.1:15101/'
EVENT_DAEMON_GET = 'ws://<IP>:8088/event/'      # ws (không mã hoá) vì chạy HTTP
EVENT_DAEMON_POLL = '/channels/'
# KHÔNG đặt EVENT_DAEMON_KEY: event server của VNOJ không có lệnh "auth" → mọi trang lỗi 500
# (EventPostingError: bad-command). Cổng 15101 chỉ nghe 127.0.0.1 nên không cần khoá.

# Email (quên mật khẩu): SMTP của trường / Gmail app password – xem dmoj-setup/02
```

`/srv/hsgj/site/websocket/config.js` (VNOJ dùng ES module, khoá đúng như `daemon.js` đọc):

```js
export default {
  get_host: "127.0.0.1", get_port: 15100,
  post_host: "127.0.0.1", post_port: 15101,
  http_host: "127.0.0.1", http_port: 15102,
  long_poll_timeout: 29000,
};
```

> Cổng event server không dùng mặc định 9996–9998 của VNOJ vì 9998 trùng cổng bridge.

## 5.6. Dựng giao diện, CSDL

```bash
# (hsgj) trong /srv/hsgj/site, venv đang bật
./make_style.sh
python manage.py collectstatic --noinput
python manage.py compilemessages
python manage.py compilejsi18n
python manage.py migrate
python manage.py loaddata navbar
python manage.py loaddata language_small
python manage.py createsuperuser        # hoặc không hỏi: DJANGO_SUPERUSER_PASSWORD=... python manage.py createsuperuser --noinput --username admin --email admin@localhost
python manage.py check --deploy    # cảnh báo về HTTPS/HSTS/cookie secure: bỏ qua khi chạy HTTP
```

## 5.7. Chạy dịch vụ bằng systemd

Dùng systemd thay supervisor (không cần thêm gói). `/srv/hsgj/uwsgi.ini`:

```ini
[uwsgi]
chdir = /srv/hsgj/site
pythonpath = /srv/hsgj/site
virtualenv = /srv/hsgj/venv
module = dmoj.wsgi
env = DJANGO_SETTINGS_MODULE=dmoj.settings   ; thiếu dòng này → mọi trang lỗi 500 "settings are not configured"
need-app = true                             ; nạp app lỗi thì dừng hẳn, không chạy "rỗng"
socket = /run/hsgj/site.sock
chmod-socket = 660
chown-socket = hsgj:nginx
master = true
processes = 4
harakiri = 60
max-requests = 1000
die-on-term = true
```

Bốn file trong `/etc/systemd/system/`:

```ini
# hsgj-site.service
[Unit]
Description=HSGJ site (uWSGI)
After=network.target mariadb.service redis.service
[Service]
User=hsgj
Group=hsgj
SupplementaryGroups=nginx      # để uWSGI chown socket sang nhóm nginx (thiếu → "chown(): Operation not permitted")
RuntimeDirectory=hsgj
ExecStart=/srv/hsgj/venv/bin/uwsgi --ini /srv/hsgj/uwsgi.ini
Restart=always
KillSignal=SIGQUIT
[Install]
WantedBy=multi-user.target

# hsgj-bridge.service
[Unit]
Description=HSGJ bridge
After=network.target mariadb.service
[Service]
User=hsgj
WorkingDirectory=/srv/hsgj/site
ExecStart=/srv/hsgj/venv/bin/python manage.py runbridged
Restart=always
KillSignal=SIGINT
[Install]
WantedBy=multi-user.target

# hsgj-celery.service
[Unit]
Description=HSGJ celery
After=redis.service
[Service]
User=hsgj
WorkingDirectory=/srv/hsgj/site
ExecStart=/srv/hsgj/venv/bin/celery -A dmoj_celery worker --concurrency=2
Restart=always
[Install]
WantedBy=multi-user.target

# hsgj-event.service
[Unit]
Description=HSGJ event server
After=network.target
[Service]
User=hsgj
WorkingDirectory=/srv/hsgj/site
ExecStart=/usr/bin/node websocket/daemon.js
Restart=always
[Install]
WantedBy=multi-user.target
```

```bash
sudo systemctl daemon-reload
sudo systemctl enable --now hsgj-site hsgj-bridge hsgj-celery hsgj-event
systemctl status 'hsgj-*' --no-pager
```

## 5.8. nginx (HTTP cổng 8088), SELinux

`/etc/nginx/conf.d/hsgj.conf`:

```nginx
server {
    listen 8088;
    server_name _;

    client_max_body_size 200M;      # tải bộ test lớn qua trang quản trị
    charset utf-8;

    location /static { alias /srv/hsgj/static; expires 30d; gzip_static on; }
    location /media  { alias /srv/hsgj/media; }
    location ~ ^/(martor|pdfcache|datacache)/ { root /srv/hsgj; internal; }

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
        uwsgi_pass unix:///run/hsgj/site.sock;
        uwsgi_read_timeout 120;
    }
}
```

```bash
# SELinux: cho nginx mở cổng 8088 (không phải cổng web chuẩn)
sudo semanage port -a -t http_port_t -p tcp 8088 || sudo semanage port -m -t http_port_t -p tcp 8088

# SELinux: cho nginx đọc tĩnh, nói chuyện với socket và cổng nội bộ
sudo setsebool -P httpd_can_network_connect 1
sudo semanage fcontext -a -t httpd_sys_content_t "/srv/hsgj/(static|media)(/.*)?"
sudo restorecon -Rv /srv/hsgj/static /srv/hsgj/media
sudo semanage fcontext -a -t httpd_var_run_t "/run/hsgj(/.*)?"
sudo restorecon -Rv /run/hsgj
sudo chmod 711 /srv/hsgj                  # nginx đi qua được thư mục home của hsgj

sudo nginx -t && sudo systemctl enable --now nginx
curl -I http://127.0.0.1:8088/            # mong đợi: HTTP/1.1 200
```

- Cổng 8088 phải trống – xem lệnh kiểm tra ở [5.0.1](#501-máy-đang-chạy-hệ-thống-khác-kiểm-tra-trước-khi-cài).
- nginx báo `bind() to 0.0.0.0:8088 failed (13: Permission denied)` → thiếu lệnh `semanage port` ở trên.
- Trang báo 502: `sudo ausearch -m avc -ts recent` xem SELinux chặn gì; sửa bằng `semanage`/`setsebool`, **không** tắt SELinux.
- Thử truy cập `http://<IP>:8088` **từ đúng mạng học sinh sẽ dùng** (mạng trường, 4G) – một số mạng chặn cổng lạ.

**Bảo mật khi chạy HTTP:** mật khẩu và bài nộp đi qua mạng không mã hoá. Chấp nhận được trong mạng nội bộ của trường; nếu học sinh vào qua Internet thì cấp mật khẩu riêng cho hệ thống (không trùng mật khẩu email), và nên chuyển sang HTTPS sớm.

### 5.8.1. Khi có tên miền: chuyển sang HTTPS

Không có tên miền riêng vẫn có thể dùng tên miễn phí trỏ về IP công khai: `<IP viết bằng dấu ->.sslip.io` (ví dụ `203-0-113-5.sslip.io`) hoặc DuckDNS (`hsgj.duckdns.org`). Let's Encrypt cần cổng **80** mở ra Internet để xác minh.

```bash
sudo dnf install -y certbot python3-certbot-nginx
sudo firewall-cmd --permanent --add-service={http,https} && sudo firewall-cmd --reload
# hsgj.conf: đổi listen 8088 → listen 80; server_name <tên miền>;
sudo nginx -t && sudo systemctl reload nginx
sudo certbot --nginx -d <tên miền>          # certbot thêm khối 443 và chuyển hướng 80 → 443
sudo systemctl enable --now certbot-renew.timer
```

Rồi sửa `local_settings.py`: `ALLOWED_HOSTS = ['<tên miền>']`, `CSRF_TRUSTED_ORIGINS`/`SITE_FULL_URL` dùng `https://<tên miền>`, `EVENT_DAEMON_GET = 'wss://<tên miền>/event/'`, thêm `SESSION_COOKIE_SECURE = CSRF_COOKIE_SECURE = True`; `sudo systemctl restart hsgj-site`. Có thể đóng cổng 8088 (`firewall-cmd --permanent --remove-port=8088/tcp`).

## 5.9. Máy chấm (3 máy chấm trên cùng máy)

```bash
# Trình biên dịch cho kỳ thi HSG
sudo dnf install -y gcc gcc-c++ python3 fpc libseccomp-devel   # fpc (Pascal) từ EPEL

sudo useradd -r -m -d /srv/judge -s /sbin/nologin judge
sudo usermod -aG hsgj judge && sudo chmod -R g+rX /srv/hsgj/problems   # máy chấm đọc test
sudo -u judge python3.12 -m venv /srv/judge/venv
sudo -u judge /srv/judge/venv/bin/pip install \
    "git+https://github.com/VNOI-Admin/judge-server.git@<commit đã thử>"

# testlib.h cho checker
sudo curl -fsSL -o /usr/local/include/testlib.h \
    https://raw.githubusercontent.com/MikeMirzayanov/testlib/master/testlib.h

cd /srv/judge && sudo -u judge /srv/judge/venv/bin/dmoj-autoconf > /tmp/runtime.yml   # xem lại: C++17/20, Python 3, Pascal
```

Commit đã thử: `2375961747a4` (master 10/10/2026, `dmoj 4.1.0`). `dmoj-autoconf` nhận: `g++11/14/17/20`, `python3`, `fpc` **và `g++-themis`, `fpc-themis`** – máy chấm VNOI có sẵn kiểu biên dịch giống Themis, không cần fork.

Đăng ký 3 máy chấm trên site, mỗi máy chấm một khoá:

```bash
# (hsgj)
for i in 01 02 03; do
  k=$(python -c "import secrets; print(secrets.token_urlsafe(48))")
  python /srv/hsgj/site/manage.py addjudge judge$i "$k" && echo "judge$i $k"
done
```

Mỗi máy chấm một file `/srv/judge/judge01.yml` (quyền `600`, chủ `judge`):

```yaml
id: judge01
key: <khoá judge01>
judge_version: 2
problem_storage_globs:
  - id: local
    glob: /srv/hsgj/problems/*
# + nội dung runtime: … từ /tmp/runtime.yml
```

> **Bắt buộc `judge_version: 2`** và kho bài dạng `{id, glob}`: site VNOJ từ 09/2026 (PR #706) từ chối máy chấm giao thức cũ – bridge ghi `Rejected old judge protocol (version 1)`, máy chấm ghi `Authentication ... failed`. `id: local` là tên kho mặc định của site khi dùng `DMOJ_PROBLEM_DATA_ROOT`; bảng `judge_judge` phải thấy `storages = ["local"]`.

`/etc/systemd/system/hsgj-judge@.service`:

```ini
[Unit]
Description=HSGJ judge %i
After=hsgj-bridge.service
[Service]
User=judge
WorkingDirectory=/srv/judge
ExecStart=/srv/judge/venv/bin/dmoj -c /srv/judge/%i.yml 127.0.0.1
Restart=always
[Install]
WantedBy=multi-user.target
```

```bash
sudo systemctl daemon-reload
sudo systemctl enable --now hsgj-judge@judge01 hsgj-judge@judge02 hsgj-judge@judge03
```

Kiểm tra: trang `/status/` thấy 3 máy chấm trực tuyến. Nếu bộ chạy thử báo lỗi ptrace/seccomp: xem `journalctl -u hsgj-judge@judge01` và `ausearch -m avc`; cách dự phòng là chạy máy chấm bằng Docker/Podman (`dmoj/judge-tier1`) như [dmoj-setup/03 – cách 2](../dmoj-setup/03-may-cham.md#33-cách-2--docker-khuyên-dùng-cho-máy-chấm-tách-riêng-hoặc-họ-centos).

## 5.10. Nạp bài và tài khoản

```bash
# Trên máy của bạn, trong repo HSG
make dmoj
rsync -a --chown=hsgj:hsgj dmoj-test/ <máy chủ>:/srv/hsgj/problems/
```

- Tạo bài: chưa có `import_hsg` thì tạo trên `/admin/` (mã bài = tên thư mục trong `dmoj-test/`), hoặc dùng lệnh có sẵn `python manage.py create_problem <mã> "<tên>" "<đề>" <dạng> <nhóm>` trong một vòng lặp đọc `bai.csv`. `create_problem` cần **nhóm bài và dạng bài đã có** (tạo trước trong `/admin/` – `loaddata` không tạo) và để giới hạn/điểm mặc định; sửa lại trong `/admin/`. Nạp cả 94 bài một lần bằng [`nap-bai/`](nap-bai/) – xem [06](06-cai-dat-ubuntu-24.04.md#64-nạp-bài).
- Sau khi rsync test: mở trang "Sửa dữ liệu test" của bài một lần hoặc chờ máy chấm tự quét (`problem_storage_globs`); nộp lời giải mẫu → AC.
- Tài khoản học sinh hàng loạt: VNOJ có sẵn `python manage.py batchadduser lop9a.csv matkhau-lop9a.csv` (CSV gồm `username`, `fullname`) – dùng ngay, chưa cần viết tính năng riêng.

## 5.11. Sao lưu

`/srv/hsgj/backup.sh` (chạy bằng `hsgj`, cron 2 giờ sáng):

```bash
#!/bin/bash
set -e
umask 077                                   # bản sao lưu chứa CSDL: chỉ hsgj đọc được
d=$(date +%F)
mariadb-dump --single-transaction -u hsgj -p'<mật khẩu CSDL>' hsgj | gzip > /srv/hsgj/backup/db-$d.sql.gz
tar -czf /srv/hsgj/backup/problems-$d.tar.gz -C /srv/hsgj problems media
find /srv/hsgj/backup -mtime +14 -delete
# + đẩy ra ngoài máy (rclone tới Google Drive / object storage)
```

`chmod 700 /srv/hsgj/backup`; `crontab -e` (hsgj): `0 2 * * * /srv/hsgj/backup.sh` – kiểm tra lại bằng `crontab -l`. Mỗi tháng thử khôi phục lên máy staging một lần.

## 5.12. Bảng kiểm tra

- [ ] `getenforce` = Enforcing; `firewall-cmd --list-all` chỉ mở `ssh` và cổng `8088/tcp`.
- [ ] `systemctl status 'hsgj-*'` – 4 dịch vụ site + 3 máy chấm đều `active (running)`.
- [ ] `http://<IP>:8088` mở được từ mạng của học sinh, giao diện tiếng Việt, đăng nhập/đăng xuất không báo lỗi CSRF.
- [ ] `/status/` có `judge01..03` (hoặc `SELECT name, online, storages FROM judge_judge` thấy `online = 1`, `["local"]`); nộp C++, Python, Pascal đều chấm được; kết quả hiện trực tiếp (event server).
- [ ] Bài có checker testlib chấm được.
- [ ] Bản sao lưu đêm đầu tiên có trong `/srv/hsgj/backup/` và ở ngoài máy.
- [ ] `local_settings.py`, `judge*.yml` quyền `600`; không nằm trong git.
- [ ] Ghi vào sổ vận hành: thẻ site, commit judge-server, ngày cài.
