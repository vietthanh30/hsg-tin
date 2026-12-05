# 4. Việt hoá

## 4.1. Chọn bản phần mềm

| | DMOJ gốc | VNOJ |
|---|---|---|
| Mã nguồn | [DMOJ/online-judge](https://github.com/DMOJ/online-judge) | [VNOI-Admin/OJ](https://github.com/VNOI-Admin/OJ) (fork của DMOJ, chạy [oj.vnoi.info](https://oj.vnoi.info)) |
| Tiếng Việt | Có bản dịch `vi` (cộng đồng dịch qua Crowdin), **còn thiếu** một số chuỗi | Đầy đủ, viết cho người Việt |
| Cập nhật | Thường xuyên, cộng đồng lớn | Theo nhịp của VNOI |
| Tính năng thêm | – | Một số tính năng cho cộng đồng VNOI (tổ chức, đề riêng, …) |
| Máy chấm | judge-server gốc | Dùng judge-server (có thể có bản fork riêng) |

**Đề xuất:** dùng **DMOJ gốc** như yêu cầu, bật tiếng Việt và tự bổ sung chuỗi còn thiếu; lấy bản dịch của VNOJ làm tham khảo. Nếu thời gian gấp và chấp nhận theo nhịp VNOI, VNOJ là phương án nhanh hơn – các bước cài đặt gần như giống hệt.

## 4.2. Bật tiếng Việt

Trong `local_settings.py`:

```python
LANGUAGE_CODE = 'vi'
LANGUAGES = [('vi', 'Tiếng Việt'), ('en', 'English')]   # chỉ hiện 2 ngôn ngữ trong menu chọn
TIME_ZONE = 'Asia/Ho_Chi_Minh'
DEFAULT_USER_TIME_ZONE = 'Asia/Ho_Chi_Minh'
USE_TZ = True
```

Sau mỗi lần sửa bản dịch:

```bash
python manage.py compilemessages
python manage.py compilejsi18n
sudo supervisorctl restart site
```

## 4.3. Bổ sung bản dịch còn thiếu

1. Tìm chuỗi chưa dịch: mở `locale/vi/LC_MESSAGES/django.po`, lọc các mục `msgstr ""`. Dùng **Poedit** hoặc lệnh:
   ```bash
   msgattrib --untranslated locale/vi/LC_MESSAGES/django.po | grep -c '^msgid'
   ```
2. Dịch theo **bảng thuật ngữ** dưới đây cho nhất quán (lấy theo cách gọi trong đề thi Hà Nội và CTOJ).
3. Bản dịch tự làm để trong một nhánh git riêng của repo site; khi cập nhật DMOJ thì gộp lại (`git merge`), sửa xung đột trong `django.po`.
4. Nên **gửi bản dịch ngược lên Crowdin của DMOJ** để lần cập nhật sau không phải gộp tay.

### Bảng thuật ngữ

| Tiếng Anh | Tiếng Việt |
|---|---|
| Problem | Bài tập / Đề bài |
| Submission | Bài nộp |
| Submit | Nộp bài |
| Contest | Kỳ thi |
| Ranking / Scoreboard | Bảng xếp hạng |
| Judge | Máy chấm |
| Test case / Batch | Test / Nhóm test (subtask) |
| Accepted (AC) | Đúng (AC) |
| Wrong Answer (WA) | Sai kết quả (WA) |
| Time Limit Exceeded (TLE) | Quá thời gian (TLE) |
| Memory Limit Exceeded (MLE) | Quá bộ nhớ (MLE) |
| Runtime Error (RTE) | Lỗi khi chạy (RTE) |
| Compile Error (CE) | Lỗi biên dịch (CE) |
| Internal Error (IE) | Lỗi hệ thống (IE) |
| Organization | Tổ chức / Trường |
| Editorial | Lời giải / Hướng dẫn |
| Points | Điểm |
| Rating | Rating (giữ nguyên) |
| Clarification | Thông báo / Giải đáp |
| Ticket | Phản hồi / Báo lỗi |

Giữ nguyên các viết tắt AC/WA/TLE/… vì học sinh đã quen, chỉ thêm chú thích tiếng Việt ở trang trợ giúp.

## 4.4. Giao diện

- **Phông chữ**: chọn phông có đủ dấu tiếng Việt (Be Vietnam Pro, Inter, Noto Sans) trong `resources/` rồi chạy lại `./make_style.sh` + `collectstatic`. Kiểm tra các ký tự "ặ ở ữ ỹ Đ" hiển thị đúng ở tiêu đề, bảng, code.
- **Logo, tên trang**: `SITE_NAME`, `SITE_LONG_NAME`, logo SVG trong `resources/icons/`.
- **Thanh menu**: sửa trong `/admin/` → **Navigation bar**: Trang chủ, Đề bài, Bài nộp, Kỳ thi, Thành viên, Tổ chức, Giới thiệu.
- **Trang tĩnh**: tạo bằng Flat pages (`/admin/` → **Flat pages**): "Giới thiệu", "Hướng dẫn nộp bài", "Câu hỏi thường gặp", "Quy định" – viết tiếng Việt.
- **Email**: mẫu email đăng ký/quên mật khẩu nằm trong `templates/registration/`; dịch lại cho tự nhiên.

## 4.5. Nội dung tiếng Việt trong đề bài

- Đề viết bằng **Markdown** (bộ soạn thảo của DMOJ có xem trước), công thức dùng LaTeX `~ x^2 ~` (DMOJ dùng dấu `~` bao công thức).
- Bảng mã CSDL `utf8mb4` (bước 2 ở [02](02-cai-dat-site.md)) – nếu đặt sai, tiếng Việt thành dấu `?`.
- Xuất PDF đề (pdfoid, tuỳ chọn): cần cài phông tiếng Việt trên máy chạy pdfoid, nếu không PDF bị lỗi dấu.
- Tìm kiếm tên bài có dấu: kiểm tra tìm "chinh phuong" có ra "chính phương" không; nếu không, cân nhắc thêm trường tên không dấu khi nhập bài (xem [05](05-de-bai-va-test.md)).
