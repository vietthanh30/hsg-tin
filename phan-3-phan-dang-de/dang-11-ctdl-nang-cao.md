# Dạng 11. Bài khó – cấu trúc dữ liệu nâng cao (3 bài)

**Vị trí:** bài 4–5, dành để phân loại giải Nhất. **Chiến thuật:** đa số học sinh nên **lấy chắc subtask** (30–50%) bằng vét cạn/công thức, chỉ làm trọn khi đã xong các bài khác.
**Lý thuyết:** [Chương 15](../phan-2-thuat-toan/15-ctdl-nang-cao.md), [Chương 12](../phan-2-thuat-toan/12-chia-de-tri-luy-thua-nhanh.md).

---

### DOANTOT – Tập đoạn tốt · HSG 2024, bài 5 · ★★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề DOANTOT](de-goc/DOANTOT.png)

</details>

Thêm lần lượt N đoạn thẳng; các đoạn giao nhau (trực tiếp hoặc qua đoạn khác) gộp thành một tập; sau mỗi lần thêm in **tích số đoạn** của các tập mod 10^9+7.
**Subtask L = R, N ≤ 30:** mô phỏng: lưu danh sách tập, gộp các tập có điểm chung, tính tích.
**Đầy đủ:** mỗi tập là một đoạn hợp [lo, hi] (hợp các đoạn giao nhau là một đoạn liên tục); lưu `map<lo, (hi, size)>` các đoạn rời nhau. Thêm [l, r]: lấy ra mọi đoạn giao [l, r], gộp lại thành một (size = 1 + Σ size). Tích: nhân **nghịch đảo modulo** size cũ (Fermat), nhân size mới. Mỗi đoạn bị lấy ra ≤ 1 lần ⇒ O(N log N).

### DD – Dãy đẹp · HSG 2023, bài 5 · ★★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề DD](de-goc/DD.png)

</details>

Đếm đoạn con liên tiếp mà sau khi sắp xếp là các số nguyên liên tiếp (n ≤ 10^5, 1 ≤ a_i ≤ n).
**Subtask n ≤ 200 / 2000:** cố định l, tăng r, duy trì max, min và mảng đánh dấu trùng; đoạn đẹp ⇔ không trùng **và** max − min = r − l ⇒ O(n²).
**Đầy đủ:** duyệt r, với mọi l hợp lệ (sau lần trùng gần nhất) giữ f(l) = max − min − (r − l) ≥ 0; cập nhật max/min bằng ngăn xếp đơn điệu + segment tree cộng đoạn, đếm số vị trí f = 0 (min và số lượng min).

### HCN1 – Hình chữ nhật · HSG 2022, bài 4 · ★★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề HCN1](de-goc/HCN1.png)

</details>

Bảng N×M ≤ 10^4×10^4 có K ≤ 1000 ô "X". Tìm hình chữ nhật con diện tích lớn nhất chứa **đúng một** "X".
**Subtask N, M ≤ 50:** tiền tố 2D, duyệt mọi hình chữ nhật O(N²M²).
**N, M ≤ 500:** cố định cặp hàng (x1, x2), mảng c[y] = số X trên cột y giữa hai hàng (cập nhật khi tăng x2) ⇒ đoạn cột dài nhất có tổng đúng 1 bằng hai con trỏ ⇒ O(N²M).
**Đầy đủ:** chỉ có K ô X ⇒ với mỗi X làm "tâm", hình chữ nhật tối ưu bị chặn bởi các X khác; duyệt biên trên/dưới theo các hàng có X (≤ K), mở rộng trái/phải tối đa ⇒ khoảng O(K²) – O(K² log K).
