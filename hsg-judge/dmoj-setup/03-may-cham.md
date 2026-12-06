# 3. Máy chấm (judge)

Hướng dẫn chính thức: <https://docs.dmoj.ca/#/judge/linux_installation>. Mã nguồn: [DMOJ/judge-server](https://github.com/DMOJ/judge-server).

Máy chấm chạy code thí sinh trong **sandbox** (seccomp + giới hạn tài nguyên của Linux), đo thời gian CPU, bộ nhớ, chặn gọi hệ thống nguy hiểm (mạng, tạo tiến trình, ghi file ngoài phạm vi).

## 3.1. Đăng ký máy chấm trên site

1. Vào `/admin/` → **Judges** → **Add**: đặt tên (`judge01`) và **key** ngẫu nhiên dài (≥ 32 ký tự).
2. Mỗi tiến trình chấm là một "judge" riêng (`judge01`, `judge02`, …), mỗi cái một key.

## 3.2. Cách 1 – cài trực tiếp (Ubuntu)

```bash
# Trình biên dịch/thông dịch cần cho kỳ thi HSG
sudo apt install -y build-essential python3-dev python3-venv fp-compiler pypy3 openjdk-21-jdk-headless
sudo adduser --system --group --home /srv/judge judge
sudo -u judge -H bash
python3 -m venv /srv/judge/venv && . /srv/judge/venv/bin/activate
pip install dmoj
dmoj-autoconf > /srv/judge/runtime.yml     # tự dò các trình biên dịch có trên máy
```

`/srv/judge/judge01.yml`:

```yaml
id: judge01
key: <key đã đặt ở 3.1>
problem_storage_globs:
  - /srv/dmoj/problems/*
# dán nội dung runtime.yml vào đây (khoá runtime:)
runtime:
  gcc: /usr/bin/gcc
  g++: /usr/bin/g++
  g++17: /usr/bin/g++
  python3: /usr/bin/python3
  pypy3: /usr/bin/pypy3
  fpc: /usr/bin/fpc
```

Chạy thử: `dmoj -c /srv/judge/judge01.yml 127.0.0.1` (kết nối tới bridge cổng 9999). Chạy chính thức bằng supervisor / systemd, mỗi judge một mục:

```ini
[program:judge01]
command=/srv/judge/venv/bin/dmoj -c /srv/judge/judge01.yml 127.0.0.1
user=judge
autorestart=true
```

Trên **Rocky/Alma/CentOS Stream 9**: thay gói bằng `gcc gcc-c++ python3.11-devel fpc pypy3 java-21-openjdk-devel` (fpc, pypy3 lấy từ EPEL); các bước còn lại giống. Nếu thiếu gói, dùng cách 2.

## 3.3. Cách 2 – Docker (khuyên dùng cho máy chấm tách riêng hoặc họ CentOS)

Ảnh có sẵn trình biên dịch:

| Ảnh | Ngôn ngữ |
|---|---|
| `dmoj/judge-tier1` | C, C++, Python, Pascal, Java, … (đủ cho thi HSG) |
| `dmoj/judge-tier2`, `tier3` | thêm nhiều ngôn ngữ khác (Go, Rust, Kotlin, …) |

```bash
docker run --name judge01 \
  --cap-add=SYS_PTRACE \
  -v /srv/dmoj/problems:/problems:ro \
  -d --restart=always \
  dmoj/judge-tier1:latest \
  run -p 9999 -c /problems/judge.yml <IP bridge> judge01 <key>
```

Cú pháp tham số có thể khác theo phiên bản ảnh: kiểm tra README của [DMOJ/judge-server](https://github.com/DMOJ/judge-server) trước khi chạy.

## 3.4. Ngôn ngữ lập trình cho kỳ thi HSG

Trên site (`/admin/` → **Languages**) chỉ **bật** các ngôn ngữ dùng trong phòng thi, tắt phần còn lại cho danh sách gọn:

| Khoá | Tên hiển thị | Ghi chú |
|---|---|---|
| `CPP17` | C++17 (g++) | Ngôn ngữ chính |
| `CPP14` | C++14 (g++) | Giống Code::Blocks/MinGW cũ ở nhiều trường |
| `PY3` | Python 3 | Đề thi Hà Nội cho phép Python |
| `PYPY3` | PyPy 3 | Python chạy nhanh hơn 5–10 lần; hữu ích cho bài nặng |
| `PAS` | Pascal (fpc) | Một số trường còn dùng |
| `C` | C (gcc) | |

Giới hạn thời gian cho Python: trong trang sửa bài, mục **Language-specific resource limits** có thể đặt riêng (ví dụ C++ 1 s, Python 3 s) nếu muốn công bằng hơn; đề thi thật thì giữ nguyên một giới hạn như đề.

### Trình biên dịch "kiểu Themis"

Máy chấm Themis (dùng trong kỳ thi HSG Việt Nam) biên dịch C++ với `-DTHEMIS`, stack lớn, liên kết tĩnh. CTOJ có runtime `g++-themis` (`-DTHEMIS -std=c++14`, stack 63 MB, `-static`). Muốn có ở DMOJ:

1. **Fork** [DMOJ/judge-server](https://github.com/DMOJ/judge-server), thêm file `dmoj/executors/CPPTHEMIS.py` kế thừa executor C++ có sẵn, đổi cờ biên dịch: `-O2 -std=c++14 -DTHEMIS -static`, đặt kích thước stack (ví dụ 64 MB) – tham khảo cách các executor C++ hiện có khai báo cờ và giới hạn.
2. Cài judge từ bản fork (`pip install git+https://.../judge-server.git@<nhánh>`), thêm `g++themis: /usr/bin/g++` vào `runtime`.
3. Trên site thêm Language mới: khoá `CPPTHEMIS`, tên "C++14 (Themis)".
4. Thử bằng chương trình đệ quy sâu 10^6 tầng: phải chạy được (không RTE vì tràn stack).

Mục tiêu: code của học sinh viết cho Themis (có `freopen`, `#ifdef THEMIS`) nộp lên web chạy giống hệt phòng thi.

## 3.5. Nhiều máy chấm

- **Cùng máy**: mỗi judge một file cấu hình, một mục supervisor; số judge ≤ số nhân CPU − 1 (để lại 1 nhân cho site/CSDL).
- **Máy khác** (phương án B ở [01](01-kien-truc-va-phan-cung.md#12-sơ-đồ-triển-khai)):
  - Bridge nghe trên IP mạng riêng: `BRIDGED_JUDGE_ADDRESS = [('10.0.0.1', 9999)]`, tường lửa chỉ cho IP máy chấm.
  - Dữ liệu bài: NFS chỉ đọc (`/srv/dmoj/problems`) **hoặc** `rsync -a --delete site:/srv/dmoj/problems/ /srv/dmoj/problems/` chạy mỗi phút bằng cron/systemd timer. Sau khi sửa test, đợi đồng bộ xong mới chấm lại.
- Site tự chia bài nộp cho judge rảnh; judge nào chỉ có một phần bài (theo `problem_storage_globs`) thì chỉ nhận bài đó.

## 3.6. Kiểm tra máy chấm

- [ ] `/status/` thấy đủ judge, cột "Ping" < 50 ms, "Load" hợp lý.
- [ ] Bài A+B: nộp C++, Python, Pascal đều AC.
- [ ] Code vòng lặp vô hạn → **TLE**; cấp phát 1 GB → **MLE**; chia cho 0 / truy cập ngoài mảng → **RTE**; in sai → **WA**.
- [ ] Code gọi `system("rm -rf /")`, mở socket, `fork()` → bị chặn (RTE/IE), máy chấm vẫn chạy bình thường.
- [ ] Code có lỗi biên dịch → **CE** kèm thông báo lỗi.
- [ ] Đo độ ổn định: nộp cùng một lời giải 10 lần, thời gian chạy chênh lệch < 10 %.
