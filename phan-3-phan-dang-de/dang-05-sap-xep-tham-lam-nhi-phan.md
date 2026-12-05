# Dạng 5. Sắp xếp, tham lam, chặt nhị phân (14 bài)

**Vị trí trong đề:** bài 2–4, chặt nhị phân xuất hiện đều đặn từ 2019. **Dấu hiệu:** "chọn sao cho tổng lớn nhất/nhỏ nhất", "chia nhóm ít nhất", có thể đổi thứ tự xử lý; nhiều truy vấn "có bao nhiêu phần tử ≤ x"; "tìm giá trị nhỏ nhất/lớn nhất sao cho…" với điều kiện **đơn điệu**.
**Kỹ thuật:** sort rồi duyệt; lập luận đổi chỗ; tiền tố/hậu tố trên mảng đã sort; `set`, `lower_bound/upper_bound`; chặt nhị phân đáp án.
**Lý thuyết:** [Chương IX](../phan-2-thuat-toan/cpp/09-sap-xep-tim-kiem-nhi-phan.md), [Chương V](../phan-2-thuat-toan/cpp/05-doan-con.md).

> **Luôn kiểm chứng tham lam** bằng vét cạn trên test nhỏ (project này đã làm cho TROCHOI1, TICHNN, TPS, TL).

Số bài `5.x` trùng với số thứ tự trong *Tập 2 – Đề thi HSG Tin Hà Nội theo dạng*; trong mỗi nhóm, bài xếp từ dễ đến khó.

| Nhóm | Bài |
|---|---|
| **5a.** Sắp xếp – tham lam | CHIANHOM (5.1), SIEUTHI (5.2), TICHNN (5.3), TROCHOI1 (5.7), CUOCTHI (5.10), GOIKEO (5.11), NUM9 (5.12) |
| **5b.** Tìm kiếm nhị phân – chặt nhị phân đáp án – tiền tố/hậu tố | VNI (5.4), DAYDEN (5.5), TL (5.6), HVCON (5.8), TPS (5.9), PTBT (5.13), BANSUNG (5.14) |

---

## 5a. Sắp xếp – tham lam

### 5.1. CHIANHOM – Chia nhóm · HSG 2015, bài 2 · ★

![Đề CHIANHOM](de-goc/CHIANHOM.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Chia n số thành ít nhóm nhất, mỗi nhóm max − min ≤ h.
**Hướng giải:** sort; mở nhóm ở số nhỏ nhất chưa được xếp, nhận mọi số ≤ số đó + h.

**Code:** [CHIANHOM.cpp](loi-giai/CHIANHOM/CHIANHOM.cpp) (tự viết)

</details>

### 5.2. SIEUTHI – Siêu thị · HSG 2017, bài 2 · ★

![Đề SIEUTHI](de-goc/SIEUTHI.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Mua ≥ k món một lần thì miễn món rẻ nhất; chia n món thành nhiều lần để trả ít nhất.
**Hướng giải:** sắp giảm, gom liên tiếp từng k món, món thứ k, 2k, … miễn phí.

**Code:** [SIEUTHI.cpp](loi-giai/SIEUTHI/SIEUTHI.cpp) (code trong sách)

</details>

### 5.3. TICHNN – Tích nhỏ nhất · Cầu Giấy 2020, bài 3 · ★★

![Đề TICHNN](de-goc/TICHNN.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Tìm i < j, a_i < a_j, tích nhỏ nhất (n ≤ 10^5).
**Hướng giải:** duyệt j, giữ `set` các phần tử trước. a_j ≥ 0: ghép với phần tử nhỏ nhất (nếu < a_j). a_j < 0: ghép với phần tử **lớn nhất còn < a_j** (`lower_bound`).

**Code:** [TICHNN.cpp](loi-giai/TICHNN/TICHNN.cpp) (tự viết)

</details>

### 5.7. TROCHOI1 – Trò chơi 1 · HSG 2024, bài 3 · ★★★

![Đề TROCHOI1](de-goc/TROCHOI1.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

N kỹ năng; nâng cấp lần đầu kỹ năng i được s_i + e_i, các lần sau được e_i. M lượt (≤ 10^9), tối đa tổng.
**Hướng giải:** tập kỹ năng được dùng S, các lượt thừa dồn vào kỹ năng e lớn nhất trong S. Cố định kỹ năng "cày" j: lấy thêm k ≤ M−1 kỹ năng khác có (s+e) lớn nhất **và** > e_j; tổng = (s_j+e_j) + (M−1−k)·e_j + Σ. Sort (s+e) giảm, tiền tố + tìm kiếm nhị phân ⇒ O(N log N).
Subtask M = 2: thử mọi cặp/một kỹ năng hai lần; M ≤ 100: QHĐ/tham lam từng lượt.

**Code:** [TROCHOI1.cpp](loi-giai/TROCHOI1/TROCHOI1.cpp) (code trong sách)

</details>

### 5.10. CUOCTHI – Cuộc thi · Chuyên Tin ĐHSP 2026, bài 2 · ★★

![Đề CUOCTHI](de-goc/CUOCTHI.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Chuyển tối đa m thí sinh giữa các địa điểm để tổng số phòng (sức chứa k) ít nhất, rồi số người chuyển ít nhất.
**Hướng giải:** địa điểm i giảm được một phòng nếu chuyển r_i = (a_i − 1) mod k + 1 người, các lần sau mỗi lần k người. Tham lam: sắp r_i tăng dần, dùng ngân sách m, không giảm quá ⌈Σa/k⌉ phòng.

**Code:** [CUOCTHI.cpp](loi-giai/CUOCTHI/CUOCTHI.cpp) (code trong sách) · [CUOCTHI.py](loi-giai/CUOCTHI/CUOCTHI.py) (code trong sách) — có sửa lỗi trong code sách (xem các dòng ghi chú `sửa:`)

</details>

### 5.11. GOIKEO – Những gói kẹo · Chuyên Tin ĐHSP 2025, bài 3 · ★★★

![Đề GOIKEO](de-goc/GOIKEO.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Mỗi giây chuyển một viên kẹo giữa hai gói; thời gian ít nhất để có m gói bằng nhau.
**Hướng giải:** sắp xếp, xét mọi đoạn m gói liên tiếp; mức chung x gần trung bình đoạn (không vượt tổng/m); chi phí = max(thiếu, thừa), tính bằng tiền tố + `upper_bound`. O(n log n).

**Code:** [GOIKEO.cpp](loi-giai/GOIKEO/GOIKEO.cpp) (code trong sách)

</details>

### 5.12. NUM9 – Num9 · THT 2024 vòng SK, bài 4 · ★★★

![Đề NUM9](de-goc/NUM9.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Chọn 9 phần tử chia thành 3 bộ ba, tổng ba tích lớn nhất.
**Hướng giải:** sắp xếp; mỗi bộ ba lấy số âm nhỏ nhất hoặc số dương lớn nhất theo 4 kiểu (âm·âm·âm, âm·âm·dương, …), thử các cách phối hợp rồi hoán vị 9 số đã chọn.

**Code:** [NUM9.cpp](loi-giai/NUM9/NUM9.cpp) (code trong sách)

</details>

## 5b. Tìm kiếm nhị phân – chặt nhị phân đáp án – tiền tố/hậu tố

### 5.4. VNI – Cổ phiếu VNI · HSG 2022, bài 5 · ★★

![Đề VNI](de-goc/VNI.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Mỗi ngày mua 1 cổ phiếu hoặc bán bao nhiêu tùy ý; Q truy vấn: lãi tối đa nếu bắt đầu từ ngày T.
**Hướng giải:** lãi mỗi ngày i = sufMax[i] − A[i] (độc lập với T!) ⇒ đáp án = tổng hậu tố từ T. O(N + Q).

**Code:** [VNI.cpp](loi-giai/VNI/VNI.cpp) (code trong sách)

</details>

### 5.5. DAYDEN – Dây đèn · HSG 2025, bài 3 · ★★

![Đề DAYDEN](de-goc/DAYDEN.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

N ≤ 10^9 bóng, M lệnh X đảo màu các bóng trong [X−K, X+K]; Q câu hỏi màu bóng P.
**Hướng giải:** bóng P bị đảo bởi lệnh X ⇔ |X − P| ≤ K. Sort X, đếm X ∈ [P−K, P+K] bằng `upper_bound − lower_bound`; lẻ ⇒ đỏ.
Subtask N, M, Q ≤ 1000: mô phỏng; N ≤ 10^5: mảng hiệu.

**Code:** [DAYDEN.cpp](loi-giai/DAYDEN/DAYDEN.cpp) (code trong sách), bản subtask: [DAYDEN_sub1.cpp](loi-giai/DAYDEN/DAYDEN_sub1.cpp), [DAYDEN_sub2.cpp](loi-giai/DAYDEN/DAYDEN_sub2.cpp)

</details>

### 5.6. TL – Triển lãm · HSG 2023, bài 4 · ★★★

![Đề TL](de-goc/TL.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Chọn tập tranh (kích thước A ≤ 10^15, giá B) tối đa S − (Amax − Amin), n ≤ 5·10^5.
**Hướng giải:** sort theo A; chọn i..j thì lấy hết tranh ở giữa. H = (P[j] − A[j]) + (A[i] − P[i−1]) ⇒ duyệt j, giữ max theo i. Subtask: n ≤ 16 vét tập con; n ≤ 5000 duyệt cặp.

**Code:** [TL.cpp](loi-giai/TL/TL.cpp) (code trong sách)

</details>

### 5.8. HVCON – Hình vuông con · HSG 2019, bài 4 · ★★

![Đề HVCON](de-goc/HVCON.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Bảng ≤ 1000×1000, chọn hình vuông k×k có **min lớn nhất**.
**Hướng giải:** chặt nhị phân giá trị v; check: có hình vuông k×k không chứa ô < v (tiền tố 2D trên mảng 0/1). Cách khác O(mn): min cửa sổ trượt bằng deque theo hàng rồi theo cột.

**Code:** [HVCON.cpp](loi-giai/HVCON/HVCON.cpp) (code trong sách)

</details>

### 5.9. TPS – Trạm phát sóng · HSG 2023, bài 3 · ★★★

![Đề TPS](de-goc/TPS.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

N ≤ 1000 trạm thu trên vòng tròn 10^6 điểm; đặt K trạm phát cùng bán kính R nhỏ nhất phủ hết.
**Hướng giải:** chặt nhị phân R; check: một trạm phủ cung dài 2R; cắt vòng tròn tại mỗi trạm thu (N cách), tham lam đếm số nhóm trên đường thẳng; ≤ K ⇒ được. O(N² log 10^6).

**Code:** [TPS.cpp](loi-giai/TPS/TPS.cpp) (code trong sách) — có sửa lỗi trong code sách (xem các dòng ghi chú `sửa:`)

</details>

### 5.13. PTBT – Phòng thủ bầu trời · Chuyên Tin ĐHSP 2026, bài 4 · ★★★

![Đề PTBT](de-goc/PTBT.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Mỗi mục tiêu bắn được trong [a_i, b_i], mỗi bệ phóng bắn 1 mục tiêu mỗi thời điểm; số bệ phóng ít nhất.
**Hướng giải:** M bệ đủ thì M+1 bệ cũng đủ ⇒ chặt nhị phân M. Kiểm tra: mô phỏng theo thời gian, hàng đợi ưu tiên lấy mục tiêu có b nhỏ nhất (hạn chót sớm nhất), nhảy cóc qua các khoảng trống. O(n log² n).

**Code:** [PTBT.cpp](loi-giai/PTBT/PTBT.cpp) (code trong sách), bản subtask: [PTBT_sub1.cpp](loi-giai/PTBT/PTBT_sub1.cpp), [PTBT_sub2.cpp](loi-giai/PTBT/PTBT_sub2.cpp) · [PTBT.py](loi-giai/PTBT/PTBT.py) (code trong sách), bản subtask: [PTBT_sub1.py](loi-giai/PTBT/PTBT_sub1.py), [PTBT_sub2.py](loi-giai/PTBT/PTBT_sub2.py) — có sửa lỗi trong code sách (xem các dòng ghi chú `sửa:`)

</details>

### 5.14. BANSUNG – Bắn súng · HSG 2026, bài 5 · ★★★

![Đề BANSUNG](de-goc/BANSUNG.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Đạn sức X giảm độ bền bia j một lượng max(0, X − (j − i)²); tìm X nhỏ nhất để bắn hết trong ≤ K phát.
**Hướng giải:** X càng lớn càng ít phát ⇒ chặt nhị phân X. Kiểm tra: duyệt bia từ trái, bắn đủ số phát ở bia sống đầu tiên, cộng dồn sát thương bằng mảng hiệu.

**Code:** [BANSUNG.cpp](loi-giai/BANSUNG/BANSUNG.cpp) (code trong sách)

</details>
