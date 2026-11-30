# PHẦN 3 – PHÂN DẠNG ĐỀ THI HSG TIN HỌC THCS HÀ NỘI

Phân tích **65 bài** (đánh số 1–66, bài 36 trống) trong *Bộ đề thi HSG môn Tin học cấp THCS thành phố Hà Nội*, gồm: đề HSG lớp 9 TP Hà Nội 2015 → 2025, đề tuyển sinh 10 chuyên Tin ĐHSP 2024, đề Tin học trẻ bảng B (2021, 2022), đề HSG quận Cầu Giấy 2020.

- 📋 [Danh sách 66 bài – tra cứu nhanh](danh-sach-bai.md)
- 📄 Đề gốc đầy đủ từng bài: bấm **"Xem đề đầy đủ"** dưới mỗi bài trong các file dạng (ảnh trong [`de-goc/`](de-goc/))
- 💻 [Lời giải C++ đã kiểm thử](loi-giai/) (41 bài; chạy `./scripts/test.sh` ở thư mục gốc)

## 1. Thống kê theo dạng

| Dạng | Số bài | Hay ở vị trí | Bài tiêu biểu |
|---|---|---|---|
| [1. Toán – công thức – đếm](dang-01-toan-cong-thuc.md) | 12 | **Bài 1** | CATHINH, HOAHOC, EVENPAIR, CAPSO2 |
| [2. Số học](dang-02-so-hoc.md) | 10 | Bài 1–3 | TONGLN1, UOCCHUNG, TIMSO3, GROBOT |
| [3. Xử lý xâu](dang-03-xau.md) | 7 | **Bài 2** | DNA, MM1, ARN, CX |
| [7. Tiền tố – mảng hiệu – hậu tố](dang-07-tien-to-mang-hieu.md) | 8 | **Bài 3–4** | TL, VNI, DCB, ITABLE1 |
| [4. Mảng đếm – map – set](dang-04-mang-dem-map.md) | 5 | Bài 2 | CHUDE, TANGQUA, BONUS2 |
| [6. Tìm kiếm nhị phân](dang-06-tim-kiem-nhi-phan.md) | 5 | Bài 3–4 | DAYDEN, TROCHOI2, TPS, HVCON |
| [8. Quy hoạch động](dang-08-quy-hoach-dong.md) | 5 | **Bài 4–5** | MUAHANG, ROBOT4, IMPPOS, MHKM |
| [5. Sắp xếp – tham lam](dang-05-sap-xep-tham-lam.md) | 4 | Bài 2–3 | TROCHOI1, TICHNN, SIEUTHI |
| [9. Mô phỏng – bảng – loang](dang-09-mo-phong-bang-loang.md) | 4 | Bài 3–4 | TROCHOI3, BANGSO1 |
| [11. Bài khó – CTDL nâng cao](dang-11-ctdl-nang-cao.md) | 3 | **Bài 5** | DOANTOT, DD, HCN1 |
| [10. Số lớn – tràn số](dang-10-so-lon-tran-so.md) | 2 | Bài 1 | MAXPRO1, KCSD |

## 2. Bản đồ vị trí bài – đề HSG lớp 9 TP Hà Nội

| Năm | Bài 1 | Bài 2 | Bài 3 | Bài 4 | Bài 5 |
|---|---|---|---|---|---|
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
| 1 – Nền tảng | 100% bài 1–2 | 1, 2, 3, 4, 10 |
| 2 – Kỹ thuật cốt lõi | ăn trọn bài 3, subtask lớn bài 4 | 5, 6, 7, 9 |
| 3 – Nâng cao | bài 4–5 | 8, 11 |

**Mỗi bài trong bộ đề:** (1) tự làm 30–60 phút, ghi rõ dạng & subtask; (2) đọc "hướng giải" trong file dạng; (3) code lại; (4) so với lời giải mẫu và chạy `./scripts/test.sh TEN_BAI`; (5) viết `brute.cpp` và đối chiếu (stress test).

> **Lưu ý bản quyền:** ảnh đề trong `de-goc/` được trích từ tài liệu PDF của chuyentin.pro bằng `scripts/trich_de.py`, chỉ dùng cho học tập cá nhân. **Không công khai repo** khi còn chứa thư mục này.
