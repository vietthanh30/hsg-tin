# 5. Đề bài và bộ test

Tài liệu chính thức: <https://docs.dmoj.ca/#/problem_format/problem_format>.

## 5.1. Tạo một bài trên web

1. `/admin/` → **Problems** → **Add problem** (hoặc nút "Tạo bài" nếu tài khoản thuộc nhóm có quyền):

   | Trường | Ví dụ | Ghi chú |
   |---|---|---|
   | Mã bài (code) | `cathinh` | chữ thường, số, không dấu; là đường dẫn `/problem/cathinh` |
   | Tên | Cá thính | tiếng Việt có dấu |
   | Đề bài | Markdown | xem 5.4 |
   | Tác giả / Người soạn | giáo viên | |
   | Nhóm (group) | HSG 9 Hà Nội | dùng như bộ lọc "Nhóm" của CTOJ |
   | Dạng (types) | Quy hoạch động, Tham lam | nhiều dạng; dùng như bộ lọc "Dạng bài" |
   | Điểm | 5 | điểm cộng vào thành tích khi AC; dùng làm "độ khó" |
   | Giới hạn thời gian / bộ nhớ | 1 s / 256 MB | |
   | Ngôn ngữ cho phép | C++, Python, Pascal | |
   | Chấm điểm từng phần (partial) | bật | bắt buộc cho kiểu chấm HSG (điểm theo số test đúng) |
   | Công khai | tắt cho tới khi kiểm tra xong | |

2. Lưu, rồi vào **Sửa dữ liệu test** (`/problem/<mã>/test_data`): tải file `.zip` chứa test, khai báo từng test/nhóm test, điểm, checker. Site sinh ra `init.yml` trong `/srv/dmoj/problems/<mã>/`.
3. Nộp lời giải mẫu → phải AC; nộp lời giải trâu (brute force) → AC ở test nhỏ, TLE ở test lớn.
4. Bật **Công khai**.

## 5.2. Định dạng `init.yml`

Mỗi bài là một thư mục `problems/<mã>/` gồm `init.yml` và file test (để thẳng hoặc trong một file zip).

### Chấm theo từng test (kiểu Themis: mỗi test một phần điểm)

```yaml
archive: cathinh.zip
test_cases:
  - {in: 01.inp, out: 01.out, points: 1}
  - {in: 02.inp, out: 02.out, points: 1}
  # ...
```

### Chấm theo nhóm test (subtask)

Nhóm chỉ được điểm khi **đúng hết** các test trong nhóm:

```yaml
archive: dayden.zip
test_cases:
  - points: 40          # Subtask 1: n ≤ 1000
    batched:
      - {in: 01.inp, out: 01.out}
      - {in: 02.inp, out: 02.out}
  - points: 60          # Subtask 2: n ≤ 10^6
    batched:
      - {in: 03.inp, out: 03.out}
      - {in: 04.inp, out: 04.out}
```

Test ví dụ trong đề nên cho 0 điểm và đặt `pretest`/hiện kết quả để học sinh xem.

### Đọc/ghi file `TENBAI.INP` / `TENBAI.OUT`

Đề HSG Hà Nội yêu cầu đọc từ `TENBAI.INP`, ghi ra `TENBAI.OUT`. Judge DMOJ hỗ trợ khai báo:

```yaml
file_io:
  input: CATHINH.INP
  output: CATHINH.OUT
```

Khi đó code có `freopen("CATHINH.INP", "r", stdin)` chạy đúng như ở phòng thi. **Kiểm tra trên phiên bản judge đang dùng** (khoá `file_io` có từ các bản judge-server gần đây); nếu không có, chọn chung một quy ước "đọc/ghi chuẩn" và ghi rõ trong đề.

Đề xuất: bài luyện tập dùng **nhập/xuất chuẩn** (đơn giản cho học sinh mới); kỳ thi thử Phần 4 dùng **file_io** để luyện đúng thể thức.

### Checker (so sánh kết quả)

| Checker | Khi nào dùng |
|---|---|
| `standard` (mặc định) | So sánh theo từ, bỏ qua khoảng trắng thừa – dùng cho hầu hết bài |
| `identical` | Phải giống từng byte |
| `floats` (`args: {precision: 6}`) | Kết quả số thực, sai số cho phép |
| `sorted` | Thứ tự các dòng/số không quan trọng |
| `bridged` + `testlib` | Bài nhiều đáp án đúng (in một cách mua bất kỳ, một đường đi bất kỳ, …): viết checker C++ bằng testlib |

```yaml
checker:
  name: bridged
  args:
    files: checker.cpp
    lang: CPP17
    type: testlib
```

Trong repo, các bài có tie-break đã quy định một đáp án duy nhất (ví dụ MHKM, XCLN) nên dùng `standard`. Các bài đề gốc cho phép nhiều đáp án (cần đọc lại đề) thì viết checker testlib.

## 5.3. Nhập 91 bài có sẵn trong repo

Dữ liệu sẵn có:

| Nguồn | Nội dung |
|---|---|
| `phan-3-phan-dang-de/loi-giai/<B>/tests/NN.inp, NN.out` | Bộ test 90 bài (9–15 test mỗi bài) |
| `phan-4-de-thi/loi-giai/<B>/tests/` | EGGS, CDIV, GIFT, GAME |
| `phan-3-phan-dang-de/loi-giai/<B>/<B>.cpp`, `.py` | Lời giải mẫu – dùng để kiểm tra sau khi nhập |
| `phan-3-phan-dang-de/de-goc/<B>.png` | Ảnh đề gốc |
| `phan-3-phan-dang-de/danh-sach-bai.md` | Tên bài, kỳ thi, dạng, độ khó ★ |
| `phan-3-phan-dang-de/dang-0*.md` | Hướng giải (dùng làm lời giải/editorial) |
| `phan-4-de-thi/*.md` | Danh sách bài của 20 đề (để tạo kỳ thi) |

### Việc cần làm

1. **Bảng siêu dữ liệu** `hsg-judge/du-lieu/bai.csv` (soạn một lần, có thể sinh nửa tự động từ `danh-sach-bai.md` rồi điền tay phần còn thiếu):

   ```csv
   ma,ten,ky_thi,nhom,dang,diem,gioi_han_tg,gioi_han_bn,file_io,checker
   CATHINH,Cá thính,HSG 2025,HSG 9 Hà Nội,Cơ bản,3,1,256,CATHINH,standard
   ```

   - `gioi_han_tg`, `gioi_han_bn`: chép từ đề gốc (ảnh PNG); đề không ghi thì 1 s / 256 MB.
   - `diem`: quy đổi từ độ khó ★ / ★★ / ★★★ → 3 / 5 / 8 (hoặc theo thang riêng).

2. **Script `scripts/xuat_dmoj.py`** (làm giống `scripts/xuat_themis.py` đã có): với mỗi bài sinh `.build/dmoj/<ma>/` gồm `<ma>.zip` (các file `NN.inp/NN.out`) và `init.yml` (mỗi test điểm bằng nhau, tổng 100; thêm `file_io`, `checker` theo `bai.csv`). Bài có subtask rõ trong đề thì khai báo `batched` bằng tay.

3. **Đề bài Markdown** `hsg-judge/de-bai/<MA>.md`:
   - Giai đoạn đầu: nhúng ảnh `![](/media/de/<MA>.png)` để có bài ngay.
   - Sau đó: gõ lại thành Markdown + LaTeX (có thể OCR ảnh rồi sửa tay), có mục *Dữ liệu vào*, *Kết quả*, *Ví dụ*, *Giới hạn/Subtask*.

4. **Lệnh nhập vào site** – một management command Django tự viết (`import_hsg`), chạy trên máy chủ:
   ```bash
   python manage.py import_hsg /path/to/.build/dmoj --csv bai.csv --statements de-bai/
   ```
   Lệnh này tạo/cập nhật `Problem` (mã, tên, đề, nhóm, dạng, điểm, giới hạn, ngôn ngữ cho phép), chép thư mục test vào `DMOJ_PROBLEM_DATA_ROOT`, và tạo **lời giải** (Solution/editorial) từ hướng giải trong `dang-0*.md` (để ẩn hoặc mở sau kỳ thi).
   Phương án đơn giản hơn cho lần đầu: tạo bài bằng tay qua trang quản trị (≈ 5 phút/bài × 91 ≈ 8 giờ).

5. **Kiểm tra tự động**: script nộp lời giải mẫu của từng bài qua API/`manage.py shell` rồi đọc kết quả; mục tiêu **91/91 AC**. Bài nào lệch thì so test với `make test` trong repo.

### Nhóm và dạng bài đề xuất

- **Nhóm** (giống bộ lọc "Nhóm" của CTOJ): HSG 9 Hà Nội · Tuyển sinh 10 chuyên Tin · Tin học trẻ bảng B · Đề kiểm tra · Luyện tập cơ bản.
- **Dạng** (theo 7 dạng của Phần 3): Cơ bản – mô phỏng · Số học – chữ số · Xâu · Đếm – cộng dồn · Sắp xếp – tham lam – chặt nhị phân · Quy hoạch động · Bảng – loang – tập đoạn.

## 5.4. Quy ước soạn đề

```markdown
Cho dãy ~a_1, a_2, \ldots, a_n~ ...

#### Dữ liệu vào
- Dòng 1: số nguyên ~n~ (~1 \le n \le 10^5~).
- Dòng 2: ~n~ số nguyên ~a_i~ (~|a_i| \le 10^9~).

#### Kết quả
Một số nguyên là ...

#### Ràng buộc
- Subtask 1 (40%): ~n \le 1000~.
- Subtask 2 (60%): không có ràng buộc gì thêm.

#### Ví dụ
```

Ví dụ đặt trong khối code (`` ``` ``) để giữ khoảng trắng; ghi chú giải thích ví dụ ngay dưới.

## 5.5. Quy trình cho giáo viên tạo bài mới

1. Viết đề (Markdown) + lời giải chuẩn + lời giải trâu + bộ sinh test.
2. Sinh 10–20 test: ví dụ, biên, ngẫu nhiên nhỏ (đối chiếu trâu), lớn đúng giới hạn.
3. Tạo bài ở chế độ **không công khai**, tải zip test, nộp lời giải chuẩn và trâu để kiểm tra.
4. Nhờ một giáo viên khác **duyệt** (testers) rồi mới công khai hoặc đưa vào kỳ thi.
5. Sửa test sau khi đã có bài nộp → dùng **Chấm lại** (rejudge) cho bài đó.
