# PHẦN 1 – KIẾN THỨC LẬP TRÌNH PYTHON ĐỂ THI

Mục tiêu: nắm chắc ngôn ngữ Python và các kỹ năng "đi thi" để **không mất điểm oan** ở bài 1, bài 2 và các subtask dễ. Mỗi bài gồm **lý thuyết + code mẫu + bài tập (có lời giải trong mục ẩn)**. Cùng các bài và bài tập như [bản C++](../cpp/README.md), nhưng nội dung viết theo đặc thù Python: không tràn số nhưng **chậm hơn C++ 30–50 lần**, chia nguyên làm tròn **xuống**, đọc dữ liệu theo **dòng**.

| # | Bài | Nội dung chính | Bài trong bộ đề liên quan |
|---|---|---|---|
| 1 | [Cấu trúc chương trình, Nhập/Xuất](01-cau-truc-chuong-trinh-va-nhap-xuat.md) | khung bài thi, đọc/ghi file, `sys.stdin.read().split()`, đọc dòng, in định dạng f-string | TG2, MQSO, VOTE |
| 2 | [Kiểu dữ liệu – không tràn số, nhưng có bẫy khác](02-kieu-du-lieu-va-tran-so.md) | `int` không giới hạn, `/` ra `float`, `//` `%` với số âm, `math.isqrt`, `Fraction` | CATHINH, HOAHOC, MAXPRO1, TIMSO3 |
| 3 | [Rẽ nhánh, vòng lặp, hàm, đệ quy](03-re-nhanh-vong-lap-ham.md) | tách chữ số (2 cách), `for…else`, hàm trả nhiều giá trị, giới hạn đệ quy | TSDB, TICHDU, TONGCS1 |
| 4 | [Mảng: list, tuple, class](04-mang-list-tuple-class.md) | list 1D/2D (bẫy `[[0]*n]*m`), bộ nhớ, sort nhiều khóa bằng `key`, duyệt 4 hướng | DIEMTHUONG, TANGQUA, DCC |
| 5 | [Xâu ký tự](05-xau-ky-tu.md) | xâu bất biến, slice, `count`/`find`/`split`/`join`, `re`, quay vòng | DNA, MM1, ARN, TIMXAU, BDXKT |
| 6 | [Thư viện chuẩn](06-thu-vien-chuan.md) | `bisect`, `set`, `dict`/`Counter`, `deque`, `heapq`, `itertools` — đối chiếu với STL | DAYDEN, TIMSO6, TAMBIA, HONSO |
| 7 | [Độ phức tạp và chiến thuật thi](07-do-phuc-tap-va-chien-thuat-thi.md) | bảng giới hạn cho Python, mẹo tăng tốc, subtask, stress test bằng Python, checklist | tất cả |

> **Trước khi chọn Python để đi thi:** kiểm tra quy chế kỳ thi có cho phép Python không, và máy chấm dùng phiên bản nào. Code trong tài liệu chạy được từ **Python 3.8**.

**Học xong phần này** → sang [Phần 2 – Thuật toán (Python)](../../phan-2-thuat-toan/python/README.md).
