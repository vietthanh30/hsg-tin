# Dạng 5. Sắp xếp – tham lam (4 bài)

**Vị trí:** bài 2–3. **Dấu hiệu:** "chọn sao cho tổng lớn nhất/nhỏ nhất", "chia nhóm ít nhất", có thể đổi thứ tự xử lý.
**Kỹ thuật:** sort rồi duyệt; lập luận đổi chỗ; tiền tố trên mảng đã sort; set để tìm "phần tử gần nhất".
**Lý thuyết:** [Chương 9](../phan-2-thuat-toan/09-sap-xep-tim-kiem-nhi-phan.md).

> **Luôn kiểm chứng tham lam** bằng vét cạn trên test nhỏ (project này đã làm cho TROCHOI1, TICHNN).

---

### TROCHOI1 – Trò chơi 1 · HSG 2024, bài 3 · ★★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề TROCHOI1](de-goc/TROCHOI1.png)

</details>

N kỹ năng; nâng cấp lần đầu kỹ năng i được s_i + e_i, các lần sau được e_i. M lượt (≤ 10^9), tối đa tổng.
**Hướng giải:** tập kỹ năng được dùng S, các lượt thừa dồn vào kỹ năng e lớn nhất trong S. Cố định kỹ năng "cày" j: lấy thêm k ≤ M−1 kỹ năng khác có (s+e) lớn nhất **và** > e_j; tổng = (s_j+e_j) + (M−1−k)·e_j + Σ. Sort (s+e) giảm, tiền tố + tìm kiếm nhị phân ⇒ O(N log N).
Subtask M = 2: thử mọi cặp/một kỹ năng hai lần; M ≤ 100: QHĐ/tham lam từng lượt. → [Lời giải](loi-giai/TROCHOI1/TROCHOI1.cpp)

### TICHNN – Tích nhỏ nhất · Cầu Giấy 2020, bài 3 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề TICHNN](de-goc/TICHNN.png)

</details>

Tìm i < j, a_i < a_j, tích nhỏ nhất (n ≤ 10^5).
**Hướng giải:** duyệt j, giữ `set` các phần tử trước. a_j ≥ 0: ghép với phần tử nhỏ nhất (nếu < a_j). a_j < 0: ghép với phần tử **lớn nhất còn < a_j** (`lower_bound`). → [Lời giải](loi-giai/TICHNN/TICHNN.cpp)

### SIEUTHI – Siêu thị · HSG 2017, bài 2 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề SIEUTHI](de-goc/SIEUTHI.png)

</details>

Mua ≥ k món một lần thì miễn món rẻ nhất; chia n món thành nhiều lần để trả ít nhất.
**Hướng giải:** sắp giảm, gom liên tiếp từng k món, món thứ k, 2k, … miễn phí. → [Lời giải](loi-giai/SIEUTHI/SIEUTHI.cpp)

### CHIANHOM – Chia nhóm · HSG 2015, bài 2 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề CHIANHOM](de-goc/CHIANHOM.png)

</details>

Chia n số thành ít nhóm nhất, mỗi nhóm max − min ≤ h.
**Hướng giải:** sort; mở nhóm ở số nhỏ nhất chưa được xếp, nhận mọi số ≤ số đó + h. → [Lời giải](loi-giai/CHIANHOM/CHIANHOM.cpp)
