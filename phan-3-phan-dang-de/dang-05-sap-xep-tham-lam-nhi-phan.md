# Dạng 5. Sắp xếp, tham lam, chặt nhị phân (9 bài)

**Vị trí trong đề:** bài 2–4, chặt nhị phân xuất hiện đều đặn từ 2019. **Dấu hiệu:** "chọn sao cho tổng lớn nhất/nhỏ nhất", "chia nhóm ít nhất", có thể đổi thứ tự xử lý; nhiều truy vấn "có bao nhiêu phần tử ≤ x"; "tìm giá trị nhỏ nhất/lớn nhất sao cho…" với điều kiện **đơn điệu**.
**Kỹ thuật:** sort rồi duyệt; lập luận đổi chỗ; tiền tố/hậu tố trên mảng đã sort; `set`, `lower_bound/upper_bound`; chặt nhị phân đáp án.
**Lý thuyết:** [Chương IX](../phan-2-thuat-toan/cpp/09-sap-xep-tim-kiem-nhi-phan.md), [Chương V](../phan-2-thuat-toan/cpp/05-doan-con.md).

> **Luôn kiểm chứng tham lam** bằng vét cạn trên test nhỏ (project này đã làm cho TROCHOI1, TICHNN, TPS, TL).

Số bài `5.x` trùng với số thứ tự trong *Tập 2 – Đề thi HSG Tin Hà Nội theo dạng*; trong mỗi nhóm, bài xếp từ dễ đến khó.

| Nhóm | Bài |
|---|---|
| **5a.** Sắp xếp – tham lam | CHIANHOM (5.1), SIEUTHI (5.2), TICHNN (5.3), TROCHOI1 (5.7) |
| **5b.** Tìm kiếm nhị phân – chặt nhị phân đáp án – tiền tố/hậu tố | VNI (5.4), DAYDEN (5.5), TL (5.6), HVCON (5.8), TPS (5.9) |

---

## 5a. Sắp xếp – tham lam

### 5.1. CHIANHOM – Chia nhóm · HSG 2015, bài 2 · ★

![Đề CHIANHOM](de-goc/CHIANHOM.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Chia n số thành ít nhóm nhất, mỗi nhóm max − min ≤ h.
**Hướng giải:** sort; mở nhóm ở số nhỏ nhất chưa được xếp, nhận mọi số ≤ số đó + h. → [Lời giải](loi-giai/CHIANHOM/CHIANHOM.cpp)

</details>

### 5.2. SIEUTHI – Siêu thị · HSG 2017, bài 2 · ★

![Đề SIEUTHI](de-goc/SIEUTHI.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Mua ≥ k món một lần thì miễn món rẻ nhất; chia n món thành nhiều lần để trả ít nhất.
**Hướng giải:** sắp giảm, gom liên tiếp từng k món, món thứ k, 2k, … miễn phí. → [Lời giải](loi-giai/SIEUTHI/SIEUTHI.cpp)

</details>

### 5.3. TICHNN – Tích nhỏ nhất · Cầu Giấy 2020, bài 3 · ★★

![Đề TICHNN](de-goc/TICHNN.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Tìm i < j, a_i < a_j, tích nhỏ nhất (n ≤ 10^5).
**Hướng giải:** duyệt j, giữ `set` các phần tử trước. a_j ≥ 0: ghép với phần tử nhỏ nhất (nếu < a_j). a_j < 0: ghép với phần tử **lớn nhất còn < a_j** (`lower_bound`). → [Lời giải](loi-giai/TICHNN/TICHNN.cpp)

</details>

### 5.7. TROCHOI1 – Trò chơi 1 · HSG 2024, bài 3 · ★★★

![Đề TROCHOI1](de-goc/TROCHOI1.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

N kỹ năng; nâng cấp lần đầu kỹ năng i được s_i + e_i, các lần sau được e_i. M lượt (≤ 10^9), tối đa tổng.
**Hướng giải:** tập kỹ năng được dùng S, các lượt thừa dồn vào kỹ năng e lớn nhất trong S. Cố định kỹ năng "cày" j: lấy thêm k ≤ M−1 kỹ năng khác có (s+e) lớn nhất **và** > e_j; tổng = (s_j+e_j) + (M−1−k)·e_j + Σ. Sort (s+e) giảm, tiền tố + tìm kiếm nhị phân ⇒ O(N log N).
Subtask M = 2: thử mọi cặp/một kỹ năng hai lần; M ≤ 100: QHĐ/tham lam từng lượt. → [Lời giải](loi-giai/TROCHOI1/TROCHOI1.cpp)

</details>

## 5b. Tìm kiếm nhị phân – chặt nhị phân đáp án – tiền tố/hậu tố

### 5.4. VNI – Cổ phiếu VNI · HSG 2022, bài 5 · ★★

![Đề VNI](de-goc/VNI.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Mỗi ngày mua 1 cổ phiếu hoặc bán bao nhiêu tùy ý; Q truy vấn: lãi tối đa nếu bắt đầu từ ngày T.
**Hướng giải:** lãi mỗi ngày i = sufMax[i] − A[i] (độc lập với T!) ⇒ đáp án = tổng hậu tố từ T. O(N + Q). → [Lời giải](loi-giai/VNI/VNI.cpp)

</details>

### 5.5. DAYDEN – Dây đèn · HSG 2025, bài 3 · ★★

![Đề DAYDEN](de-goc/DAYDEN.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

N ≤ 10^9 bóng, M lệnh X đảo màu các bóng trong [X−K, X+K]; Q câu hỏi màu bóng P.
**Hướng giải:** bóng P bị đảo bởi lệnh X ⇔ |X − P| ≤ K. Sort X, đếm X ∈ [P−K, P+K] bằng `upper_bound − lower_bound`; lẻ ⇒ đỏ.
Subtask N, M, Q ≤ 1000: mô phỏng; N ≤ 10^5: mảng hiệu. → [Lời giải](loi-giai/DAYDEN/DAYDEN.cpp)

</details>

### 5.6. TL – Triển lãm · HSG 2023, bài 4 · ★★★

![Đề TL](de-goc/TL.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Chọn tập tranh (kích thước A ≤ 10^15, giá B) tối đa S − (Amax − Amin), n ≤ 5·10^5.
**Hướng giải:** sort theo A; chọn i..j thì lấy hết tranh ở giữa. H = (P[j] − A[j]) + (A[i] − P[i−1]) ⇒ duyệt j, giữ max theo i. Subtask: n ≤ 16 vét tập con; n ≤ 5000 duyệt cặp. → [Lời giải](loi-giai/TL/TL.cpp)

</details>

### 5.8. HVCON – Hình vuông con · HSG 2019, bài 4 · ★★

![Đề HVCON](de-goc/HVCON.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Bảng ≤ 1000×1000, chọn hình vuông k×k có **min lớn nhất**.
**Hướng giải:** chặt nhị phân giá trị v; check: có hình vuông k×k không chứa ô < v (tiền tố 2D trên mảng 0/1). Cách khác O(mn): min cửa sổ trượt bằng deque theo hàng rồi theo cột. → [Lời giải](loi-giai/HVCON/HVCON.cpp)

</details>

### 5.9. TPS – Trạm phát sóng · HSG 2023, bài 3 · ★★★

![Đề TPS](de-goc/TPS.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

N ≤ 1000 trạm thu trên vòng tròn 10^6 điểm; đặt K trạm phát cùng bán kính R nhỏ nhất phủ hết.
**Hướng giải:** chặt nhị phân R; check: một trạm phủ cung dài 2R; cắt vòng tròn tại mỗi trạm thu (N cách), tham lam đếm số nhóm trên đường thẳng; ≤ K ⇒ được. O(N² log 10^6). → [Lời giải](loi-giai/TPS/TPS.cpp)

</details>
