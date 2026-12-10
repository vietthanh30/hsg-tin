# 3. Cài đặt từ repo `hsg-judge-online`

Tài liệu cài đặt của VNOJ ([wiki Installation](https://github.com/VNOI-Admin/OJ/wiki/Installation)) nói: các bước **gần như giống hệt** tài liệu DMOJ, chỉ khác là clone repo VNOJ. Vì vậy phần này dựa trên [dmoj-setup/02](../dmoj-setup/02-cai-dat-site.md) và [dmoj-setup/03](../dmoj-setup/03-may-cham.md), chỉ ghi những chỗ khác.

> Wiki của VNOJ viết năm 2021 (Node.js 12, …), một số chỗ đã cũ. Khi cài, ưu tiên phiên bản ghi trong `requirements.txt`, `package.json` của repo và tài liệu DMOJ hiện hành.

## 3.1. Máy dev (Docker)

VNOI có repo [VNOI-Admin/vnoj-docker](https://github.com/VNOI-Admin/vnoj-docker) dựng VNOJ bằng Docker Compose.

1. Cài Docker Desktop (macOS/Windows) hoặc Docker Engine (Linux).
2. Clone `vnoj-docker`, đọc README của nó, trỏ phần mã nguồn site sang repo `hsg-judge-online` (thay cho `VNOI-Admin/OJ`) – thường là một submodule hoặc biến đường dẫn; chép cấu hình này vào `hsg-judge-online/docker/` để cả nhóm dùng chung.
3. `docker compose up -d`, tạo tài khoản quản trị (`python manage.py createsuperuser` trong container site).
4. Chép 5 bài thử từ repo HSG: `rsync -a ../HSG/dmoj-test/{cathinh,vote,dayden,tiepsuc,mhkm} <thư mục problems của container>/`.
5. Tạo bài trên web với đúng mã, nộp lời giải mẫu → AC.

Nếu `vnoj-docker` không hợp phiên bản: dùng máy ảo Ubuntu 24.04 (Multipass, UTM, VirtualBox) và cài như 3.2.

## 3.2. Máy chủ Ubuntu 24.04

Đã cài thử thật ngày 10/12/2026 – từng lệnh, lỗi gặp phải và cách sửa: [06-cai-dat-ubuntu-24.04.md](06-cai-dat-ubuntu-24.04.md). Bảng dưới là tổng quan.

Làm theo [dmoj-setup/02 – mục 2.1](../dmoj-setup/02-cai-dat-site.md#21-ubuntu-2404) với các thay đổi:

| Bước | DMOJ gốc | VNOJ / hsg-judge-online |
|---|---|---|
| Thư mục | `/srv/dmoj` | `/srv/hsgj` (site: `/srv/hsgj/site`, test: `/srv/hsgj/problems`) |
| Lấy mã nguồn | `git clone --recursive https://github.com/DMOJ/online-judge.git site` | `git clone --recursive https://github.com/<tài khoản>/hsg-judge-online.git site && cd site && git checkout <thẻ phát hành>` |
| Submodule | `site-assets` | `resources/libs` (DMOJ/site-assets) **và** `resources/vnoj` (VNOI-Admin/vnoj-static): `git submodule update --init --recursive` |
| Python | theo DMOJ | Python **3.12** có sẵn của Ubuntu 24.04 – đã thử, `pip install -r requirements.txt` không lỗi (CI của VNOJ cũng dùng 3.12) |
| Node.js | NodeSource | Bản LTS hiện hành (22.x), **không** dùng Node 12 như wiki cũ |
| `local_settings.py` | mẫu DMOJ | Lấy `deploy/local_settings.example.py` trong repo, điền bí mật. Bắt buộc `DMOJ_PROBLEM_DATA_ROOT = '/srv/hsgj/problems'`; `CACHES` dùng Redis; tuỳ chọn `SITE_FULL_URL`, `DISCORD_WEBHOOK` |
| Tìm kiếm toàn văn | – | VNOJ khuyên cân nhắc tắt (issue #4 của VNOJ) nếu gây chậm hoặc lỗi với MariaDB |
| Bridge | `manage.py runbridged` | Giữ nguyên `manage.py runbridged` (đã thử) |
| Dữ liệu mẫu | `loaddata navbar`, `language_small` | Như DMOJ. Nếu chạy `loaddata demo`: nút "home" trong admin trỏ `localhost:8081` – sửa ở `/admin/` → Sites |
| Cấu hình nginx, uWSGI, supervisor | tự viết | Dùng file trong `deploy/` của repo (đã đổi đường dẫn `/srv/hsgj`) |

Thứ tự lệnh sau khi có `local_settings.py` (giống DMOJ):

```bash
./make_style.sh
python manage.py collectstatic --noinput
python manage.py compilemessages && python manage.py compilejsi18n
python manage.py migrate
python manage.py loaddata navbar && python manage.py loaddata language_small
python manage.py createsuperuser
```

Gói thành script `deploy/scripts/cai-dat.sh` (chạy lại được nhiều lần, không phá dữ liệu cũ) để lần cài sau – staging, khôi phục – chỉ cần một lệnh.

## 3.3. Máy chủ Rocky Linux 9 / AlmaLinux 9 / CentOS Stream 9

Sổ tay đầy đủ từng lệnh: [05-cai-dat-centos-stream-9.md](05-cai-dat-centos-stream-9.md).

Như 3.2, cộng các khác biệt hệ điều hành ở [dmoj-setup/02 – mục 2.2](../dmoj-setup/02-cai-dat-site.md#22-khác-biệt-trên-centos-stream-9--rocky-9--alma-9): `dnf` + EPEL/CRB, `python3.11-devel`, `mariadb-connector-c-devel`, firewalld, **SELinux** (`httpd_can_network_connect`, nhãn thư mục tĩnh và socket). Dùng `deploy/systemd/*.service` thay supervisor nếu không muốn cài supervisor từ EPEL.

## 3.4. Máy chấm

Theo [dmoj-setup/03](../dmoj-setup/03-may-cham.md), thay mã nguồn máy chấm bằng bản của VNOI:

```bash
python3 -m venv /srv/judge/venv && . /srv/judge/venv/bin/activate
pip install git+https://github.com/VNOI-Admin/judge-server.git@<commit đã thử>
dmoj-autoconf > /srv/judge/runtime.yml
```

- **`judge.yml` phải có `judge_version: 2`** và kho bài dạng `{id: local, glob: …}` – site VNOJ hiện hành từ chối máy chấm giao thức cũ ([06 – lỗi 4](06-cai-dat-ubuntu-24.04.md#62-lỗi-đã-gặp-và-cách-sửa-đã-sửa-vào-05)).
- **`testlib.h`**: VNOJ yêu cầu chép `testlib.h` vào thư mục include của g++ trên máy chấm (ví dụ `/usr/include/testlib.h`) để biên dịch checker testlib.
- Docker: README của `VNOI-Admin/judge-server` vẫn dùng tên ảnh DMOJ (`dmoj/judge-tier1`); nếu cần đúng bản VNOI, tự dựng ảnh từ thư mục `.docker/` của repo đó.
- Ghi lại commit judge-server đang dùng vào sổ vận hành; site và máy chấm cập nhật **cùng nhau**.
- Wiki VNOJ ghi: nếu cài máy chấm từ PyPI (`pip install dmoj`) thì site phải ở thẻ tương ứng (ví dụ `v2.1.0`). Cài máy chấm từ repo VNOI như trên để tránh lệch phiên bản.

## 3.5. Kiểm tra sau cài đặt

Dùng bảng nghiệm thu ở [dmoj-setup/README](../dmoj-setup/README.md#bảng-kiểm-tra-nghiệm-thu), cộng thêm:

- [ ] Giao diện tiếng Việt mặc định, đổi sang tiếng Anh được.
- [ ] Ảnh/logo từ submodule `resources/vnoj` hiển thị (không lỗi 404).
- [ ] Checker testlib biên dịch được trên máy chấm (thử một bài có `checker.cpp`).
- [ ] Chân trang có link tới mã nguồn `hsg-judge-online` (AGPL).
