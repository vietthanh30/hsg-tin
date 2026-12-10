# 2. Repo `hsg-judge-online`: clone VNOJ

## 2.1. Repo nào chứa gì

| Repo | Nội dung | Ghi chú |
|---|---|---|
| **`hsg-judge-online`** (mới) | Mã nguồn site = VNOJ + phần tuỳ biến (`hsg_extra/`, `resources/hsg/`, `templates/hsg/`, `deploy/`) | Repo chính của hệ thống |
| `HSG` (repo này) | Tài liệu, lời giải, test gốc, `dmoj-test/`, tài liệu thiết kế `hsg-judge/` | Không chứa mã nguồn site |
| `VNOI-Admin/judge-server` | Máy chấm | Dùng nguyên bản – đã có sẵn `g++-themis`, `fpc-themis` (kiểm tra khi cài thử, [06](06-cai-dat-ubuntu-24.04.md)). Chỉ fork (repo `hsg-judge-online-judge`) khi phải sửa máy chấm |
| `VNOI-Admin/vnoj-static`, `DMOJ/site-assets` | Submodule tài nguyên giao diện | Giữ nguyên URL; chỉ fork `vnoj-static` nếu phải sửa ảnh/logo trong đó |

## 2.2. Hai cách tạo repo

| | A. Nút **Fork** trên GitHub | B. **Repo mới** + đẩy mã nguồn VNOJ lên (đề xuất) |
|---|---|---|
| Thao tác | Bấm Fork ở `VNOI-Admin/OJ`, đổi tên thành `hsg-judge-online` | Tạo repo trống `hsg-judge-online`, clone VNOJ rồi `git push` toàn bộ lịch sử |
| Riêng tư | Fork của repo công khai **không** đặt riêng tư được | Được (nhưng AGPL vẫn yêu cầu công bố mã nguồn cho người dùng, xem [01](01-thiet-ke-he-thong.md#17-giấy-phép-agpl-30)) |
| Hiện "forked from VNOI-Admin/OJ" | Có | Không (ghi công trong README) |
| Pull request mặc định trỏ về | VNOI (dễ bấm nhầm) | Chính repo mình |
| Đồng bộ VNOJ gốc | Nút "Sync fork" hoặc remote `upstream` | Remote `upstream` |

Chọn **B**: tách bạch, tránh mở nhầm PR sang VNOI, vẫn giữ toàn bộ lịch sử để gộp bản cập nhật.

## 2.3. Các bước tạo repo (cách B)

> **Đã làm ngày 06/12/2026:** repo riêng tư [vietthanh30/hsg-judge-online](https://github.com/vietthanh30/hsg-judge-online), gốc VNOJ `3b4577391edb` (25/11/2026), thẻ `vnoj-goc-20261206`, nhánh mặc định `main`. Bản clone trên máy: `../hsg-judge-online` (cạnh repo HSG). Các lệnh dưới đây giữ lại để làm lại khi cần.

```bash
# 1. Tạo repo trống trên GitHub tên hsg-judge-online (không tạo README/LICENSE để tránh xung đột)
gh repo create <tài khoản>/hsg-judge-online --private \
    --description "HSG Judge – hệ thống chấm bài HSG Tin học, dựa trên VNOJ/DMOJ"

# 2. Clone VNOJ kèm submodule
git clone --recursive https://github.com/VNOI-Admin/OJ.git hsg-judge-online
cd hsg-judge-online

# 3. Đổi remote: origin = repo mình, upstream = VNOJ
git remote rename origin upstream
git remote add origin git@github.com:<tài khoản>/hsg-judge-online.git
git remote set-url --push upstream DISABLED     # chặn đẩy nhầm lên VNOI

# 4. Ghi lại điểm xuất phát
git log -1 --format='%H %cd' > /tmp/vnoj-goc.txt
git tag vnoj-goc-$(date +%Y%m%d)

# 5. Đẩy lên: nhánh master của VNOJ giữ nguyên làm nhánh theo dõi upstream
git push -u origin master
git push origin --tags

# 6. Nhánh làm việc chính
git switch -c main
git push -u origin main
gh repo edit <tài khoản>/hsg-judge-online --default-branch main
```

Kiểm tra: `git submodule status` thấy đủ `resources/libs` và `resources/vnoj`; `git remote -v` thấy `origin` (mình) và `upstream` (VNOI, push bị chặn).

## 2.4. Nhánh và phiên bản

| Nhánh / thẻ | Vai trò |
|---|---|
| `master` | **Bản sao nguyên** của `upstream/master`, không commit gì riêng. Chỉ cập nhật bằng `git pull upstream master` |
| `main` | Nhánh chính = VNOJ + tuỳ biến HSG. Mặc định của repo |
| `feature/<tên>` | Mỗi tính năng/giao diện một nhánh, gộp vào `main` qua pull request |
| `sync/vnoj-<ngày>` | Nhánh gộp bản VNOJ mới vào `main` (xem 2.6) |
| Thẻ `v2026.12.0`, `v2026.12.1`, … | Bản phát hành; máy chủ chỉ chạy theo thẻ |

Bảo vệ nhánh `main` trên GitHub: bắt buộc qua PR, CI xanh (xem [04](04-phat-trien-va-trien-khai.md#44-kiểm-thử-và-ci)).

## 2.5. Cấu trúc thư mục sau khi thêm phần riêng

```
hsg-judge-online/
├── (toàn bộ mã nguồn VNOJ: judge/, dmoj/, templates/, resources/, locale/, websocket/, ...)
├── hsg_extra/                   app Django: tính năng riêng
│   ├── models.py, views.py, urls.py, admin.py
│   ├── templates/hsg_extra/
│   ├── management/commands/import_hsg.py   nạp bài từ dmoj-test/
│   └── tests/
├── resources/hsg/               màu, phông, logo (SCSS riêng)
├── templates/hsg/               đoạn template riêng
├── deploy/
│   ├── local_settings.example.py   KHÔNG chứa mật khẩu thật
│   ├── nginx/hsgj.conf
│   ├── supervisor/hsgj.conf  (hoặc systemd/*.service cho Rocky)
│   ├── uwsgi.ini
│   └── scripts/  cai-dat.sh, cap-nhat.sh, sao-luu.sh
├── docker/                      docker-compose cho máy dev
├── HSG.md                       giới thiệu bản tuỳ biến, ghi công VNOJ/DMOJ, cách đồng bộ
└── LICENSE                      giữ nguyên AGPL-3.0
```

`.gitignore` bổ sung: `dmoj/local_settings.py`, `*.env`, `static/` (sinh ra), thư mục dữ liệu bài, file sao lưu.

## 2.6. Đồng bộ bản mới của VNOJ

Mỗi 1–2 tháng (không làm trong tuần có kỳ thi):

```bash
git fetch upstream
git switch master && git merge --ff-only upstream/master && git push origin master

git switch -c sync/vnoj-$(date +%Y%m%d) main
git merge master                       # gộp VNOJ mới vào bản HSG
# sửa xung đột: thường ở locale/vi, templates đã sửa, urls.py, settings
git submodule update --init --recursive
pip install -r requirements.txt && python manage.py migrate   # trên máy dev
# chạy test + thử tay theo bảng nghiệm thu, rồi mở PR vào main
```

- Xung đột ít khi phần riêng nằm trong `hsg_extra/`, `resources/hsg/`, `templates/hsg/`, `deploy/`.
- Migration của `hsg_extra` chỉ phụ thuộc migration của VNOJ đã phát hành; sau khi gộp chạy `python manage.py makemigrations --check` để chắc không có migration lạc.
- Sau khi gộp vào `main`: chạy trên staging với bản sao CSDL rồi mới gắn thẻ phát hành.

## 2.7. Đóng góp ngược cho VNOJ

Sửa lỗi hoặc bản dịch có ích chung → làm trên nhánh tách từ `master` (không lẫn phần HSG), đẩy lên một fork riêng của `VNOI-Admin/OJ` rồi mở PR sang VNOI. Càng nhiều thứ được nhận vào VNOJ gốc, phần phải tự giữ càng ít.

## 2.8. Bảng kiểm tra

- [ ] Repo `hsg-judge-online` có đủ lịch sử VNOJ, thẻ `vnoj-goc-<ngày>`.
- [ ] `master` trùng `upstream/master`; `main` là nhánh mặc định, được bảo vệ.
- [ ] Không có mật khẩu/key nào trong repo (`git log -p | grep -i -E 'password|secret|key'` chỉ ra mẫu).
- [ ] `HSG.md` ghi công VNOJ, DMOJ và giấy phép AGPL-3.0; chân trang site có link mã nguồn.
