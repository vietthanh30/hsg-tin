# 1. Kiến trúc và phần cứng

## 1.1. Các thành phần của DMOJ

DMOJ gồm hai phần mềm tách biệt: **site** (trang web) và **judge** (máy chấm).

| Thành phần | Phần mềm | Vai trò |
|---|---|---|
| Site | Django (Python 3), chạy bằng **uWSGI** | Trang web: đề bài, nộp bài, kỳ thi, bảng xếp hạng, quản trị |
| Web server | **nginx** | Nhận HTTPS, phục vụ file tĩnh, chuyển tiếp tới uWSGI và event server |
| CSDL | **MariaDB** (hoặc MySQL 8), bảng mã `utf8mb4` | Người dùng, bài, bài nộp, kỳ thi |
| Bộ đệm, hàng đợi | **Redis** | Cache của Django, hàng đợi cho Celery |
| Tác vụ nền | **Celery** | Chấm lại hàng loạt, tính rating, gửi email, … |
| Bridge | `manage.py runbridged` | Cầu nối site ↔ máy chấm: gửi bài nộp cho judge, nhận kết quả |
| Event server | Node.js (`websocket/daemon.js`) | Đẩy kết quả chấm, bảng xếp hạng **trực tiếp** tới trình duyệt qua WebSocket |
| Judge | gói Python `dmoj` (hoặc Docker `dmoj/judge-tier*`) | Biên dịch, chạy code trong sandbox (seccomp), so sánh output |
| Dữ liệu bài | Thư mục `problems/<mã bài>/` | `init.yml` + file test (thường nén `.zip`). Site ghi, judge đọc |
| (Tuỳ chọn) pdfoid, texoid, mathoid | dịch vụ phụ | Xuất đề ra PDF, vẽ công thức/đồ hình phía máy chủ |

Luồng một bài nộp:

```
Trình duyệt ──HTTPS──> nginx ──> uWSGI (Django) ──> MariaDB (lưu bài nộp)
                                      │
                                      └──> bridge (cổng 9998 nội bộ)
                                              │
                         judge 1..n <──9999──┘   (judge chủ động kết nối tới bridge)
                                              │ kết quả từng test
                                      bridge ──> MariaDB + event server ──WebSocket──> trình duyệt
```

## 1.2. Sơ đồ triển khai

### Phương án A – một máy chủ (khuyên dùng lúc đầu)

Mọi thứ trên một máy; máy chấm chạy cùng máy, đọc trực tiếp thư mục `problems/`.

```
┌───────────────── VPS / máy chủ (Ubuntu 24.04) ─────────────────┐
│ nginx :443  →  uWSGI (site)   MariaDB   Redis   Celery          │
│ bridge :9998/:9999 (chỉ 127.0.0.1)   event server :15100–15102  │
│ judge01, judge02, judge03 (mỗi tiến trình chấm ≈ 1 nhân CPU)    │
│ /srv/dmoj/problems  (dữ liệu bài, dùng chung site + judge)      │
└─────────────────────────────────────────────────────────────────┘
```

### Phương án B – tách máy chấm (khi > 150 thí sinh/kỳ thi)

```
máy site (4 vCPU, 8 GB) ──mạng riêng / WireGuard──> máy chấm 1, 2, … (mỗi máy 4–8 vCPU)
       /srv/dmoj/problems  ──rsync/NFS (chỉ đọc)──>  /srv/dmoj/problems
```

- Máy chấm kết nối **ra** cổng 9999 của bridge, nên chỉ cần mở 9999 trên mạng riêng.
- Dữ liệu bài đồng bộ bằng NFS chỉ đọc, hoặc `rsync` định kỳ / sau mỗi lần sửa test (xem [03](03-may-cham.md#35-nhiều-máy-chấm)).
- Máy chấm nên là máy **ảo riêng hoặc máy vật lý**, không dùng chung CPU quá tải để thời gian chạy ổn định.

## 1.3. Cấu hình máy theo quy mô

Ước lượng tải kỳ thi: 100 thí sinh × 5 bài × 3 lần nộp ≈ 1.500 bài nộp / 150 phút ≈ 10 bài/phút. Mỗi bài ~12 test, trung bình ~0,3 s/test + 1–2 s biên dịch ≈ 5–6 s/bài. Cần ≈ 1 tiến trình chấm cho tải trung bình; lúc cao điểm (30 phút cuối gấp 4–5 lần) cần **3–4 tiến trình**.

| Quy mô | Site | Máy chấm | Ổ đĩa |
|---|---|---|---|
| Lớp học, ≤ 50 thí sinh cùng lúc | 1 máy 2 vCPU / 4 GB (cả site + 1–2 judge) | chung | 40 GB SSD |
| Trường, ≤ 150 thí sinh (đề xuất) | 1 máy 4 vCPU / 8 GB (site + 3 judge) | chung | 80 GB SSD |
| Nhiều trường, ≤ 500 thí sinh | 4 vCPU / 8 GB | 2 máy × 8 vCPU / 8 GB (6–7 judge mỗi máy) | site 100 GB, judge 40 GB |

Ghi chú:
- Bộ test hiện có trong repo ≈ 120 MB (91 bài); để dư cho bài mới: ≥ 20 GB cho `problems/`.
- Mỗi tiến trình chấm dùng tối đa = giới hạn bộ nhớ của bài (thường 256 MB) + ~100 MB.
- Dùng **CPU thật** (không phải loại "burstable"/chia sẻ) cho máy chấm, nếu không thời gian chạy dao động, chấm TLE sai.
- Bắt buộc kiến trúc **x86-64** cho máy chấm (sandbox của DMOJ hỗ trợ tốt nhất); ARM64 có hỗ trợ nhưng ít ngôn ngữ hơn.

## 1.4. Chọn hệ điều hành

| Hệ điều hành | Hết hỗ trợ | Đánh giá |
|---|---|---|
| **Ubuntu 24.04 LTS** | 2029 (2034 với Ubuntu Pro) | **Khuyên dùng.** Tài liệu DMOJ viết cho Debian/Ubuntu; có sẵn gói MariaDB, Redis, Node.js, g++, fpc, python3 |
| Ubuntu 22.04 LTS | 2027 | Dùng được |
| Rocky Linux 9 / AlmaLinux 9 | 2032 | Dùng được, thay `apt` bằng `dnf`, bật EPEL/CRB, cấu hình SELinux, firewalld (xem [02](02-cai-dat-site.md#22-khác-biệt-trên-centos-stream-9--rocky-9--alma-9)) |
| CentOS Stream 9 | ~2027 | Như Rocky 9 nhưng là bản "đi trước" RHEL, cập nhật nhiều hơn; hợp máy thử, không lý tưởng cho máy chính |
| CentOS 7 / 8 | **Đã hết hỗ trợ** (2024 / 2021) | **Không dùng**: Python, gcc quá cũ, không còn bản vá bảo mật |

Nếu máy chủ bắt buộc là họ CentOS mà gặp khó khăn với gói phần mềm, có thể chạy **máy chấm bằng Docker** (`dmoj/judge-tier1`) – ảnh Docker đã có sẵn trình biên dịch, không phụ thuộc gói của hệ điều hành.

## 1.5. Cổng mạng

| Cổng | Dịch vụ | Mở ra ngoài? |
|---|---|---|
| 22 | SSH | Chỉ IP quản trị (hoặc đổi cổng + khoá bằng key) |
| 80, 443 | nginx | **Có** (80 chỉ để chuyển sang 443 và gia hạn chứng chỉ) |
| 9999 | bridge ← judge | Chỉ `127.0.0.1` (phương án A) hoặc mạng riêng (phương án B) |
| 9998 | bridge ← site | Chỉ `127.0.0.1` |
| 15100–15102 | event server | Chỉ `127.0.0.1` (nginx chuyển tiếp `/event/` và `/channels/`) |
| 3306, 6379 | MariaDB, Redis | Chỉ `127.0.0.1` |
