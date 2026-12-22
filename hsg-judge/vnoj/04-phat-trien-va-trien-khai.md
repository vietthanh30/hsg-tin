# 4. Phát triển và triển khai

## 4.1. Quy trình một thay đổi

```
issue trên GitHub  →  nhánh feature/<tên> từ main  →  sửa trên máy dev
   →  PR vào main (CI chạy)  →  review  →  gộp  →  gắn thẻ vYYYY.MM.n
   →  staging (thử)  →  production (ngoài giờ thi)
```

Mỗi PR nhỏ, một việc; mô tả có ảnh chụp trước/sau với thay đổi giao diện.

## 4.2. Đổi giao diện

Theo các mức đã bàn (mức càng thấp càng ít xung đột khi đồng bộ VNOJ):

| Mức | Việc | Cách làm trong `hsg-judge-online` |
|---|---|---|
| 0 | Tên trang, menu, trang tĩnh, bài blog | `/admin/` (không đổi code) – ghi lại cấu hình vào `deploy/fixtures/` (`manage.py dumpdata`) để dựng lại được |
| 1 | Màu, phông, logo, giao diện tối | `resources/hsg/hsg-theme.scss`: chỉ khai báo biến màu và ghi đè lớp CSS; nạp sau cùng (một dòng `@import`/`<link>` trong template gốc). Chạy lại `./make_style.sh` + `collectstatic` |
| 2 | Bố cục trang (trang chủ, trang bài) | Sửa template; đoạn mới để trong `templates/hsg/`, template gốc chỉ thêm `{% include "hsg/..." %}` |

**Đã làm (v2026.12.0, 10/12/2026):** thanh *Đang làm kỳ thi* bám dưới menu (tên kỳ thi, thời gian còn lại, nút Về kỳ thi / Bài đã nộp / Bảng xếp hạng) thay ô nổi `#contest-info` của VNOJ, và nút *← Quay lại kỳ thi* trên trang đề và trang kết quả bài nộp – `templates/hsg/thanh-ky-thi.html`, `templates/hsg/nut-ve-ky-thi.html`; template gốc chỉ thêm 1 dòng include (đánh dấu `{# HSG #}`).

**v2026.12.1 (10/12/2026):** trang kỳ thi của VNOJ để bảng bài dưới phần thể lệ, nên hai nút trên trỏ tới `/contest/<mã>#danh-sach-bai` và một đoạn script trong `thanh-ky-thi.html` cuộn thẳng tới bảng bài (chừa chỗ cho menu và thanh kỳ thi). **v2026.12.2 (10/12/2026):** bỏ cách cuộn đó, tách thành 2 nút: *Về kỳ thi* (`/contest/<mã>`) và *Danh sách bài* (`/problems/`, toàn bộ bài như menu).

**v2026.12.3 (11/12/2026):** bảng xếp hạng `/users/` mặc định xếp theo **Điểm** (`performance_points`) thay cho rating (`default_sort` trong `judge/views/user.py`). Lý do: chưa có kỳ thi nào tính rating nên mọi người hoà rating, bảng xếp theo tài khoản mới tạo trước – điểm thấp vẫn đứng trên. Điểm = điểm cao nhất mỗi bài, xếp giảm dần, nhân 0,98514^i, cộng 0,05 × số bài AC.

**v2026.12.4 (22/12/2026) – nút *Tải test*:** trang kết quả bài nộp giữ nguyên; khi mở một test **không AC** (WA, TLE, IR, MLE…), góc phải khung Input/Kết quả có thêm nút *Tải test* → file `<MÃ_BÀI>_testNN.zip` chứa **cả** file input và file output (đáp án) **đầy đủ**, giữ tên file gốc trong bộ test (vd. `07.inp`, `07.out`); phần xem trước vẫn chỉ hiện 60 kí tự. Chỉ hiện khi người xem đã thấy được Input/Kết quả (quyền xem test của bài, `testcase_visibility_mode`) và xem được bài nộp; URL `/submission/<id>/test/<số test>` kiểm tra lại cả hai quyền. Code: `judge/views/hsg_tai_test.py`, `templates/hsg/nut-tai-test.html`; template gốc và `dmoj/urls.py` chỉ thêm dòng đánh dấu `HSG`.

**Bản ghi test cho bài nạp bằng `nap_bai.py` (22/12/2026):** `nap_bai.py` chỉ chép `init.yml` + zip lên `/srv/hsgj/problems/` (máy chấm chấm được) mà không tạo `ProblemData`/`ProblemTestCase` trong CSDL, nên 161/221 bài không hiện Input/Kết quả và nút *Tải test*. Đã chạy [`nap-bai/tao_ban_ghi_test.py`](nap-bai/tao_ban_ghi_test.py) (`GHI=1 manage.py shell < tao_ban_ghi_test.py`; không có `GHI=1` là chạy thử): tạo bản ghi cho **157 bài / 1.653 dòng** theo đúng `init.yml` (kể cả bài chấm theo nhóm), không ghi lại `init.yml`/zip (đã đối chiếu md5 442 file), CSDL tăng ~0,2 MB. **Bỏ qua 4 bài dùng `checker.py`** (`bbag`, `liqlis`, `nkpalin`, `qbstr`): đừng bấm lưu trang *Sửa dữ liệu test* của các bài này – site sẽ sinh lại `init.yml` với trình chấm chuẩn. Sao lưu trước khi chạy: `/srv/hsgj/backup/db-2026-12-22-truoc-tao-test.sql.gz`.

Kiểm tra mỗi thay đổi giao diện: sáng/tối, điện thoại (360 px), chữ tiếng Việt có dấu, trang đề có công thức, bảng xếp hạng kỳ thi.

## 4.3. Thêm tính năng

Viết trong app `hsg_extra/` (mức 3). Danh sách đề xuất, theo thứ tự:

| # | Tính năng | Thành phần trong `hsg_extra` |
|---|---|---|
| 1 | **Nạp bài từ repo HSG** (`import_hsg`) | Lệnh `manage.py import_hsg <thư mục dmoj-test> --csv bai.csv`: tạo/cập nhật Problem, nhóm, dạng, điểm, giới hạn, đề; `--contests` tạo 20 kỳ thi Phần 4 |
| 2 | **Danh sách bài theo 7 dạng** (lộ trình luyện) | Model `DanhSachBai` (tên, mô tả, thứ tự), `MucDanhSach` (bài, thứ tự); trang `/lo-trinh/`; hiện % bài đã AC của người xem |
| 3 | **Tạo tài khoản hàng loạt** | **Đã có bản script** [`tai-khoan/tao_tai_khoan.py`](tai-khoan/README.md): danh sách họ tên → tên đăng nhập, mật khẩu, gán lớp (đã chạy thử). Chuyển thành lệnh `manage.py tao_tai_khoan` |
| 4 | **Bài tập về nhà có hạn nộp** | Model `BaiTapVeNha` (tổ chức, danh sách bài, hạn); trang giáo viên xem ai đã/chưa AC |
| 5 | Bài của ngày | Lệnh cron chọn bài, khối hiển thị trên trang chủ |
| 6 | Trình biên dịch kiểu Themis | **Có sẵn** trong máy chấm VNOI (`g++-themis`, `fpc-themis` – `dmoj-autoconf` tự nhận, [06](06-cai-dat-ubuntu-24.04.md)); chỉ cần thêm ngôn ngữ tương ứng trong `/admin/` → Languages và thử với một bài |

Quy ước cho `hsg_extra`:
- Không sửa model của VNOJ; cần thêm trường thì tạo model riêng nối `OneToOneField`/`ForeignKey` tới model gốc.
- Chuỗi hiển thị bọc `gettext` (`_("...")`) và viết tiếng Việt trong `locale/vi` của app.
- Quyền: dùng permission của Django (`hsg_extra.can_manage_homework`), gán cho nhóm "Giáo viên".
- Mỗi tính năng có test (`hsg_extra/tests/`).

## 4.4. Kiểm thử và CI

GitHub Actions trên mỗi PR vào `main`:

| Bước | Lệnh |
|---|---|
| Cài phụ thuộc (có cache pip) | `pip install -r requirements.txt` |
| Kiểm tra code | `flake8` (VNOJ yêu cầu trước khi gửi PR); `prettier --check websocket/` cho JS |
| Migration | `python manage.py makemigrations --check --dry-run` |
| Test | `python manage.py test hsg_extra` với MariaDB + Redis dạng service container |
| Dựng giao diện | `./make_style.sh` không lỗi |

Kiểm thử tay trước khi phát hành: bảng nghiệm thu ([dmoj-setup/README](../dmoj-setup/README.md#bảng-kiểm-tra-nghiệm-thu)) trên staging.

## 4.5. Nạp dữ liệu bài

1. Trong repo HSG: `make dmoj` → `dmoj-test/` (94 bài).
2. Soạn `bai.csv` (tên, nhóm, dạng, điểm, giới hạn) – xem [dmoj-setup/05](../dmoj-setup/05-de-bai-va-test.md#53-nhập-91-bài-có-sẵn-trong-repo).
3. `rsync -a dmoj-test/ <máy chủ>:/srv/hsgj/problems/`
4. Trên máy chủ: `python manage.py import_hsg /srv/hsgj/problems --csv bai.csv --contests`.
5. Script nộp lời giải mẫu cho mọi bài, đọc kết quả: **94/94 AC**.

## 4.6. Đưa lên máy chủ

`deploy/scripts/cap-nhat.sh <thẻ>` làm tuần tự:

```bash
cd /srv/hsgj/site
git fetch --tags origin && git checkout <thẻ>
git submodule update --init --recursive
. ../venv/bin/activate && pip install -r requirements.txt
./make_style.sh && python manage.py collectstatic --noinput
python manage.py compilemessages && python manage.py compilejsi18n
python manage.py migrate
sudo supervisorctl restart all       # hoặc systemctl restart hsgj-*
```

- Trước khi chạy: sao lưu CSDL (`deploy/scripts/sao-luu.sh`).
- Quay lui: `cap-nhat.sh <thẻ cũ>`; nếu bản mới có migration thì khôi phục CSDL từ bản sao lưu vừa tạo.
- Không cập nhật trong tuần có kỳ thi.

Vận hành hằng ngày (sao lưu, giám sát, bảo mật, xử lý sự cố) như [dmoj-setup/07](../dmoj-setup/07-van-hanh-bao-mat.md), đổi đường dẫn `/srv/dmoj` → `/srv/hsgj`.
