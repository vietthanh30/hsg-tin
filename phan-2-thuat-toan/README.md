# PHẦN 2 – THUẬT TOÁN THAM KHẢO

| Bản | Vào học | Nội dung |
|---|---|---|
| **C++** | [cpp/](cpp/README.md) | chép nguyên văn bản gốc: đề, lời giải, code mẫu C++/Pascal (giữ cả lỗi gốc, có ghi chú) |
| **Python** | [python/](python/README.md) | cùng đề, ví dụ và ý tưởng; code viết lại bằng Python, đã sửa lỗi và chạy thử với ví dụ của đề, kèm mẹo cho Python chạy đủ nhanh |

Dùng chung cho cả hai bản:
- 📕 [thuat_toan_NQV.pdf](thuat_toan_NQV.pdf) — bản gốc 123 trang, có mục lục bấm được.
- [`hinh/`](hinh/) — hình minh họa cắt từ bản gốc.

| Chương | C++ | Python |
|---|---|---|
| I. Các kỹ thuật cần lưu ý | [C++](cpp/01-ky-thuat-can-luu-y.md) | [Python](python/01-ky-thuat-can-luu-y.md) |
| II. Xử lý số lớn | [C++](cpp/02-xu-ly-so-lon.md) | [Python](python/02-xu-ly-so-lon.md) |
| III. Công thức toán học | [C++](cpp/03-cong-thuc-toan-hoc.md) | [Python](python/03-cong-thuc-toan-hoc.md) |
| IV. Mảng đếm – map | [C++](cpp/04-mang-dem-map.md) | [Python](python/04-mang-dem-map.md) |
| V. Đoạn con | [C++](cpp/05-doan-con.md) | [Python](python/05-doan-con.md) |
| VI. Bảng con | [C++](cpp/06-bang-con.md) | [Python](python/06-bang-con.md) |
| VII. Số học | [C++](cpp/07-so-hoc.md) | [Python](python/07-so-hoc.md) |
| VIII. Toán tổ hợp | [C++](cpp/08-to-hop.md) | [Python](python/08-to-hop.md) |
| IX. Sort – tìm kiếm nhị phân | [C++](cpp/09-sap-xep-tim-kiem-nhi-phan.md) | [Python](python/09-sap-xep-tim-kiem-nhi-phan.md) |
| X. Quy hoạch động | [C++](cpp/10-quy-hoach-dong.md) | [Python](python/10-quy-hoach-dong.md) |
| XI. Vét cạn quay lui | [C++](cpp/11-vet-can-quay-lui.md) | [Python](python/11-vet-can-quay-lui.md) |
| XII. Stack – Queue – Deque | [C++](cpp/12-stack-queue-deque.md) | [Python](python/12-stack-queue-deque.md) |
| XIII. Loang | [C++](cpp/13-loang.md) | [Python](python/13-loang.md) |
| XIV. CTDL nâng cao | [C++](cpp/14-ctdl-nang-cao.md) | [Python](python/14-ctdl-nang-cao.md) |

**Chấm bài:** [`loi-giai/`](loi-giai/) có 64 bài (mọi bài có đề, trừ RUTTIEN5 – chưa có đề, EVENPAIR – đã có ở Phần 3), mỗi bài một thư mục:

| File | Nội dung |
|---|---|
| `de.md` | đề tách từ chương C++ |
| `<MA>.cpp` | code trong sách (bỏ `freopen`; lỗi chép đã sửa, đánh dấu `// sửa:`); bài sách chỉ có đoạn hàm/Python hoặc code sai thì tự viết; code sách chỉ đủ subtask giữ ở `<MA>_sub1.cpp` (FINDDIGIT, RUTTIEN3) |
| `<MA>.py` | code Python của bản [python/](python/README.md) |
| `tests/` | 10 test: ví dụ trong đề + test sinh ngẫu nhiên theo giới hạn đề ([`sinh_test.py`](loi-giai/sinh_test.py), seed cố định) |
| `checker.py` | BBAG, LIQLIS, NKPALIN, QBSTR – nhiều đáp án đúng, checker kiểm tra tính hợp lệ |

Output test sinh bằng `<MA>.cpp`, đối chiếu với `<MA>.py` trên mọi test (khớp 100 %). `make test` chấm cả Phần 2; `make dmoj` xuất sang `dmoj-test/`.

**Cách học mỗi chương:** đọc đề → tự làm sub 1 → đọc phần giải và code mẫu → làm các bài trong bộ đề → so với lời giải ở [Phần 3](../phan-3-phan-dang-de/README.md).

**Luyện đề thi thử:** khi đã học xong các chương, làm đề trọn vẹn 150 phút ở [Phần 4](../phan-4-de-thi/README.md) (ví dụ Đề kiểm tra số 2: CDIV – Chương VII số học, GIFT và GAME – Chương X quy hoạch động).
