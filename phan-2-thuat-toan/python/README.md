# PHẦN 2 – THUẬT TOÁN THAM KHẢO (PYTHON)

Bản Python của **Cẩm nang thuật toán** (tài liệu lý thuyết dành cho học sinh chuyên Tin – https://oj.chuyentin.pro/contest/thuattoan). Đề bài, ví dụ, hình minh họa và ý tưởng giải giữ nguyên như [bản C++](../cpp/README.md); **code được viết lại bằng Python** và đã chạy thử với ví dụ của đề (các bài nặng còn được đo thời gian với dữ liệu lớn nhất). Hình minh họa dùng chung thư mục [`hinh/`](../hinh/).

📕 **Bản gốc dạng PDF:** [thuat_toan_NQV.pdf](../thuat_toan_NQV.pdf) — 123 trang. Đầu mỗi chương có link mở thẳng trang tương ứng trong PDF.

> **Khác với bản C++:**
> - Code Python **đã sửa** các lỗi đánh máy của bản gốc, và cả những chỗ sai thuật toán đã kiểm chứng: XDX (chương III), TIMUOC, TONGSLUOC, PTNS (chương VII) — bản C++ có ghi chú tương ứng.
> - Python chậm hơn C++ khoảng 30–50 lần với vòng lặp thuần. Mỗi chương chỉ ra cách viết cho nhanh: đọc/ghi một lần, dùng hàm có sẵn (`sum`, `sorted`, `bisect`, `accumulate`, cắt lát `p[i*i::i]` khi sàng), tránh đệ quy sâu.
> - Một số bài có **thêm** cách giải ngắn hơn nhờ thư viện Python (`math.isqrt`, `pow(a, n, m)`, `Counter`, `heapq`…) hoặc cách giải đủ điểm mà bản gốc chưa có (FINDDIGIT, TONGHV, RUTTIEN3, segment tree không đệ quy).

| Chương | Nội dung | Bài luyện | Bài trong bộ đề Hà Nội (Phần 3) |
|---|---|---|---|
| [I. Các kỹ thuật cần lưu ý](01-ky-thuat-can-luu-y.md) | môi trường Python, nhập/xuất file, đọc dòng, đọc input không biết số dòng, xâu ↔ số | FDTHCN, CBXAUMAX, TONGDSN, TONGSN, FINDDIGIT | MQSO, TG2 |
| [II. Xử lý số lớn](02-xu-ly-so-lon.md) | so sánh, cộng, nhân số lớn với số nhỏ, cộng–nhân 2 số lớn | SO, CONGSLN, NHAN, CONGNHAN | KCSD, MAXPRO1 |
| [III. Công thức toán học](03-cong-thuc-toan-hoc.md) | dãy cách đều, chia 2 dãy, đếm bội, bao hàm–loại trừ, chữ số cuối lũy thừa, chu kỳ, hoán vị, TKNP giá trị, số đối xứng | CACHDEU, TODASO, DEMBOI1, CHIAHET2, DEMBOI, CSCC, DEMCS2, TIMSO2, TONGHV, XEPHINH, XDX | CATHINH, HOAHOC, EVENPAIR, CAPSO1/2, TBG |
| [IV. Mảng đếm – map](04-mang-dem-map.md) | mảng đếm số nguyên, ký tự, map | SONN2, CHUCAI | CHUDE, TANGQUA, TAMBIA, BONUS2 |
| [V. Đoạn con](05-doan-con.md) | trượt cửa sổ, dãy vòng tròn, tiền tố – hậu tố, tổng đoạn con, tăng đoạn | DAYCON1034, DAYVONG, TH, DOANLT, TANGDOAN | TL, VNI, DCB, CHIAMANG, DAYDEN |
| [VI. Bảng con](06-bang-con.md) | tổng bảng con, tăng bảng con, bảng hình thoi | TONGBANGCON, TANGBANG, BHTHOI | DUONGBANG, HVCON, ITABLE1 |
| [VII. Số học](07-so-hoc.md) | chính phương, mod, ước, UCLN–BCNN, nguyên tố, sàng, sàng đoạn, TSNT, Legendre, ước chính phương | CPHUONG, DSCP, KCHUSO, TIMUOC, UCLN, BCNN, KTNT, PNUMBER, TONGSLUOC, Nhà toán học, TSNT, PTNS, CHUSO0, UOCCP | TONGLN1, UOCCHUNG, TIMSO3, GROBOT, SNTLN, PHUONGTRINH, TAOSO |
| [VIII. Toán tổ hợp](08-to-hop.md) | quy tắc cộng, nhân, tổ hợp, chỉnh hợp, hoán vị | EVENPAIR | EVENPAIR |
| [IX. Sort – tìm kiếm nhị phân](09-sap-xep-tim-kiem-nhi-phan.md) | sort tăng / giảm / theo khóa (`key`), tìm kiếm nhị phân, `bisect` | SORTTANG, SORTGIAM, CHON, XUATHIEN | DAYDEN, TROCHOI2, TPS, HVCON, SIEUTHI |
| [X. Quy hoạch động](10-quy-hoach-dong.md) | bậc thang, LIS (O(n²), O(n log n)), nhiều mảng, cái túi, xâu con chung, xâu đối xứng | BACTHANG1, LIQLIS, LINEGAME, BBAG, QBSTR, NKPALIN | MUAHANG, ROBOT4, IMPPOS, MHKM, XCLN |
| [XI. Vét cạn quay lui](11-vet-can-quay-lui.md) | vét for, quay lui, chia để trị – lũy thừa nhanh | RUTTIEN1–5, POWER | subtask nhỏ mọi bài, PUZZLE |
| [XII. Stack – Queue – Deque](12-stack-queue-deque.md) | stack (list), đoạn trái dài nhất, queue, deque (`collections.deque`, min cửa sổ) | STACK, DCTRAI, QUEUE860, MINIMUM | HVCON (cách 2) |
| [XIII. Loang](13-loang.md) | loang BFS trên bảng | MLT | BANGSO1, DCC |
| [XIV. CTDL nâng cao](14-ctdl-nang-cao.md) | heap (`heapq`), segment tree | QBHEAP, QUERY | DOANTOT, DD |

**Cách học mỗi chương:** đọc đề → tự làm sub 1 → đọc phần giải và code mẫu → làm các bài trong bộ đề ở cột cuối → so với lời giải ở [Phần 3](../../phan-3-phan-dang-de/README.md).

**Luyện đề thi thử:** làm đề trọn vẹn 150 phút ở [Phần 4](../../phan-4-de-thi/README.md) — Đề kiểm tra số 2 dùng [Chương VII](07-so-hoc.md) (CDIV) và [Chương X](10-quy-hoach-dong.md) (GIFT, GAME).
