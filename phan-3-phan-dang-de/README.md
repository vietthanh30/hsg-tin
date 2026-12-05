# PHẦN 3 – PHÂN DẠNG ĐỀ THI HSG TIN HỌC THCS HÀ NỘI

Phân tích **90 bài**: 64 bài của *Bộ đề thi HSG môn Tin học cấp THCS thành phố Hà Nội* (đánh số 1–66, bài 36 trống, bỏ bài 35 EGGS) gồm đề HSG lớp 9 TP Hà Nội 2015 → 2025, tuyển sinh 10 chuyên Tin ĐHSP 2024, Tin học trẻ bảng B (2021, 2022), HSG quận Cầu Giấy 2020; và **26 bài mới** từ *Tuyển tập đề thi Tin 9* (chuyentin.pro): HSG lớp 9 Hà Nội 2026, tuyển sinh 10 chuyên Tin KHTN và ĐHSP (2025, 2026), Tin học trẻ bảng B 2024 vòng sơ khảo.

- 📋 [Danh sách bài – tra cứu nhanh](danh-sach-bai.md)
- 📄 Mỗi bài trong các file dạng hiện sẵn đề gốc đầy đủ (ảnh trong [`de-goc/`](de-goc/)); hướng giải được ẩn trong mục **"💡 Hướng giải"** — tự làm trước rồi mới mở
- 💻 [Lời giải](loi-giai/): **79 bài dùng nguyên code C++ trong *Tuyển tập đề thi Tin 9*** (10 bài có thêm code Python của sách; các bản subtask của sách lưu thành `<MA_BAI>_sub1.cpp`, …). 9 bài sách không có giữ lời giải C++ tự viết; 11 bài có thêm bản Python tự viết. Tổng 88 bài có C++, 21 bài có Python. Chạy `./scripts/test.sh` ở thư mục gốc.
- 🔧 Code của sách được giữ nguyên; chỗ nào sai (12 bài: DRB, HONSO, MAXA, MHKM, XCLN, DUONGBANG, TPS, VOTE, DCB, GROBOT, PUZZLE, MUASACH1 bản Python, và một số bản subtask) đã được sửa ngay trong code, mỗi chỗ có dòng ghi chú `sửa:` nói rõ lỗi gốc và cách sửa.
- 🧪 **Bộ test cho cả 90 bài** (9–15 test mỗi bài, tổng 960) trong `loi-giai/<MA_BAI>/tests/`. Tự làm bài trong `exe/` rồi chấm bằng `make cham BAI=<MA_BAI>`. Chấm cả lớp bằng Themis: `make themis` xuất toàn bộ test sang cấu trúc thư mục của Themis (`.build/themis/` và `.build/themis.zip`).

<details><summary>Test được tạo thế nào, và các chỗ đề chưa rõ</summary>

- Mỗi bài có: ví dụ trong đề, trường hợp biên (giá trị nhỏ nhất/lớn nhất, "không tồn tại"), test ngẫu nhiên nhỏ và test lớn theo từng subtask.
- Đáp án được tính bằng một lời giải vét cạn viết độc lập. Bài có lời giải mẫu: vét cạn và lời giải mẫu phải cho cùng kết quả trên mọi test vét cạn chạy kịp; test lớn lấy đáp án từ lời giải mẫu. Bài chưa có lời giải mẫu: đáp án lấy từ vét cạn (và đối chiếu thêm với lời giải ở Phần 1 nếu có), nên test lớn nhất chỉ ở cỡ vét cạn chạy được, chưa đủ để kiểm tra giới hạn thời gian.
- File test lớn được giữ dưới khoảng 2 MB, nên nhiều bài chưa có test đúng giới hạn tối đa của đề.
- Cách hiểu đã chọn ở những chỗ đề chưa rõ:
  - **DOANTOT:** đoạn mới chạm nhiều tập đẹp thì gộp tất cả thành một tập (đúng quy tắc "hai tập giao nhau thì gộp").
  - **MHKM:** khi nhiều cách mua cùng đạt giá trị lớn nhất, chọn cách có k₁ lớn nhất, rồi k₂ lớn nhất, …
  - **TBG:** ví dụ 2 trong đề ghi thiếu số ("10 2"); test dùng "10 3 2" cho khớp lời giải thích.
  - **DUONGBANG:** đường băng được đặt theo cả hai chiều (d hàng × r cột hoặc r hàng × d cột).
  - **XCLN:** in số đã bỏ chữ số 0 ở đầu; không có xâu chung toàn chữ số thì in -1.

</details>

## 1. Thống kê theo dạng

Chia theo **7 dạng của *Tập 2 – Đề thi HSG Tin Hà Nội theo dạng***; số bài `x.y` trong từng file trùng với số thứ tự trong Tập 2 (26 bài mới đánh số tiếp theo trong từng dạng). Mỗi dạng có các nhóm nhỏ theo kỹ thuật (1a, 1b, …) và link tới chương lý thuyết tương ứng ở [Phần 2](../phan-2-thuat-toan/README.md).

| Dạng | Số bài | Nhóm kỹ thuật | Hay ở vị trí | Bài tiêu biểu |
|---|---|---|---|---|
| [1. Bài cơ bản: công thức, điều kiện, mô phỏng](dang-01-co-ban.md) | 17 | công thức – đếm · lấy dư – tràn số · duyệt mảng đơn giản | **Bài 1** | CATHINH, HOAHOC, EVENPAIR, MAXPRO1 |
| [2. Số học và chữ số](dang-02-so-hoc-chu-so.md) | 18 | chữ số – sinh số · ước – nguyên tố – sàng · đếm cặp – phương trình | Bài 1–2 | TONGLN1, UOCCHUNG, TIMSO3, GROBOT |
| [3. Xử lí xâu](dang-03-xau.md) | 10 | | **Bài 2** | DNA, MM1, ARN, CX, XCLN |
| [4. Đếm, cộng dồn, mảng hiệu, hai con trỏ](dang-04-dem-cong-don.md) | 17 | mảng đếm – map · cộng dồn – mảng hiệu – hai con trỏ | **Bài 2–4** | CHUDE, BONUS2, DCB, ITABLE1 |
| [5. Sắp xếp, tham lam, chặt nhị phân](dang-05-sap-xep-tham-lam-nhi-phan.md) | 14 | sắp xếp – tham lam · tìm kiếm / chặt nhị phân | **Bài 3–4** | TROCHOI1, DAYDEN, TPS, TL |
| [6. Quy hoạch động](dang-06-quy-hoach-dong.md) | 8 | | **Bài 4–5** | MUAHANG, ROBOT4, IMPPOS, MHKM |
| [7. Bảng, mô phỏng, loang và tập đoạn](dang-07-bang-loang-tap-doan.md) | 6 | | **Bài 4–5** | TROCHOI3, BANGSO1, HCN1, DOANTOT |

## 2. Bản đồ vị trí bài – đề HSG lớp 9 TP Hà Nội

| Năm | Bài 1 | Bài 2 | Bài 3 | Bài 4 | Bài 5 |
|---|---|---|---|---|---|
| 2026 | CHOXUAN · *toán* | CANBANG · *đếm/set* | KHOANGCACH · *xâu + tiền tố* | XOADOAN · *tiền tố + deque* | BANSUNG · *TKNP + mảng hiệu* |
| 2025 | CATHINH · *toán* | DNA · *xâu* | DAYDEN · *TKNP* | TROCHOI3 · *mô phỏng* | MUAHANG · *QHĐ* |
| 2024 | HOAHOC · *toán* | UOCCHUNG · *số học* | TROCHOI1 · *tham lam* | ROBOT4 · *QHĐ/LIS* | DOANTOT · *CTDL* |
| 2023 | TG2 · *toán* | MM1 · *xâu* | TPS · *TKNP* | TL · *tiền tố* | DD · *CTDL* |
| 2022 | DRB · *toán* | ARN · *xâu* | TBG · *toán* | HCN1 · *bảng 2D* | VNI · *hậu tố* |
| 2021 | MAXPRO1 · *tràn số* | VOTE · *mảng đếm* | DELROW · *xâu/hash* | ITABLE1 · *mảng hiệu* | |
| 2020 | KCSD · *số lớn* | CHUDE · *mảng đếm* | SNTLN · *số học* | MHKM · *QHĐ cái túi* | |
| 2019 | CAPSO1 · *toán* | BDKH · *mô phỏng* | CX · *xâu/tham lam* | HVCON · *TKNP + 2D* | |
| 2018 | TSDB · *số học* | TANGQUA · *mảng đếm* | XCLN · *QHĐ xâu* | TAMBIA · *đếm + sort* | |
| 2017 | DEMSO · *sàng* | SIEUTHI · *tham lam* | BDXKT · *xâu* | DUONGBANG · *tiền tố 2D* | |
| 2016 | TICHDU · *số học* | DIEMTHUONG · *tiền tố* | TIMXAU · *xâu* | DCC · *bảng* | |
| 2015 | PHUONGTRINH · *số học* | CHIANHOM · *tham lam* | TAOSO · *số học* | BANGSO1 · *loang* | |

## 3. Nhận xét xu hướng

1. **Cấu trúc đề:** 4 bài (đến 2021) → **5 bài** (từ 2022), thời gian 150 phút. Thang điểm gần đây 5 – 5 – 4 – 3 – 3: bài 1–2 chiếm một nửa số điểm, bài 3–5 chia subtask.
2. **Bài 1** luôn là toán/số học O(1) nhưng **dữ liệu lớn** (10^9 – 10^18): mất điểm chủ yếu do tràn số.
3. **Bài 2** thường là xâu (2022, 2023, 2025) hoặc số học/mảng đếm.
4. **Bài 3–4** xoay quanh: tiền tố/mảng hiệu, tìm kiếm nhị phân (trên mảng hoặc trên đáp án), tham lam sau sắp xếp.
5. **Bài 5** (từ 2022): QHĐ hoặc CTDL nâng cao; đề gần đây thích **bảng/không gian rất lớn** buộc phải "nén" (TROCHOI3, ROBOT4, IMPPOS, BONUS2, DAYDEN với N = 10^9).
6. **Subtask** chiếm 40–80% điểm các bài khó ⇒ luôn có lời giải vét cạn trước.

## 4. Chiến lược ôn theo dạng

| Giai đoạn | Mục tiêu | Dạng |
|---|---|---|
| 1 – Nền tảng | 100% bài 1–2 | 1, 2, 3, nhóm 4a |
| 2 – Kỹ thuật cốt lõi | ăn trọn bài 3, subtask lớn bài 4 | 4b, 5 |
| 3 – Nâng cao | bài 4–5 | 6, 7 |

**Mỗi bài trong bộ đề:** (1) tự làm 30–60 phút, ghi rõ dạng & subtask; (2) đọc "hướng giải" trong file dạng; (3) code lại; (4) so với lời giải mẫu và chạy `./scripts/test.sh TEN_BAI`; (5) viết `brute.cpp` và đối chiếu (stress test).

> **Lưu ý bản quyền:** ảnh đề trong `de-goc/` được trích từ tài liệu PDF của chuyentin.pro bằng `scripts/trich_de.py`, chỉ dùng cho học tập cá nhân. **Không công khai repo** khi còn chứa thư mục này.
