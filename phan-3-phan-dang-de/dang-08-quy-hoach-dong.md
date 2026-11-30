# Dạng 8. Quy hoạch động (5 bài)

**Vị trí:** bài 4–5 (bài phân loại). **Dấu hiệu:** "lớn nhất/nhỏ nhất/số cách" với các lựa chọn phụ thuộc nhau theo thứ tự; đường đi trên bảng chỉ sang phải/xuống; chọn đồ vật có giới hạn tiền/khối lượng; xâu con chung.
**Lý thuyết:** [Chương 10](../phan-2-thuat-toan/10-quy-hoach-dong.md).

> **Mẹo đặc trưng đề Hà Nội:** bảng **rất lớn** (10^9) nhưng ít điểm đặc biệt ⇒ đường đi phải/xuống = **dãy con không giảm** ⇒ LIS O(k log k) (ROBOT4, IMPPOS).

---

### MUAHANG – Mua hàng · HSG 2025, bài 5 · ★★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề MUAHANG](de-goc/MUAHANG.png)

</details>

N quầy trên một hàng, quầy i bán sản phẩm A_i mất T_i phút, đi giữa 2 quầy kề mất 1 phút; mua đủ sản phẩm 1, 2, …, M theo thứ tự, thời gian nhỏ nhất.
**Hướng giải:** dp[i] = thời gian nhỏ nhất mua xong sản phẩm A_i tại quầy i = T_i + min (dp[j] + |i − j|) với A_j = A_i − 1. Bỏ trị tuyệt đối: quét trái→phải giữ min(dp[j] − j), phải→trái giữ min(dp[j] + j) ⇒ O(N).
Subtask M = 1: min T; N ≤ 2000: O(N²). → [Lời giải](loi-giai/MUAHANG/MUAHANG.cpp)

### ROBOT4 – Thử thách robot · HSG 2024, bài 4 · ★★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề ROBOT4](de-goc/ROBOT4.png)

</details>

Bảng ≤ 1000×1000, robot đi phải/xuống/chéo; Q ≤ 10^5 truy vấn X: tối đa số ô A mod K = X trên đường đi.
**Hướng giải:** tập ô đi qua được ⇔ hàng và cột không giảm ⇒ với mỗi số dư, LIS không giảm của cột (theo thứ tự hàng rồi cột). Tính trước cho mọi số dư (tổng NM ô), trả lời bằng tra cứu.
Subtask M = 1: đếm; M, N, K ≤ 300: QHĐ bảng cho mỗi X. → [Lời giải](loi-giai/ROBOT4/ROBOT4.cpp)

### IMPPOS – Vị trí quan trọng · THT 2022 vòng CK, bài 3 · ★★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề IMPPOS](de-goc/IMPPOS.png)

</details>

Bảng 10^9×10^9, k ≤ 10^5 ô quà, đi phải/xuống. Đếm ô quà mà bỏ đi thì số quà tối đa giảm.
**Hướng giải:** LIS f[i] (kết thúc tại i), g[i] (bắt đầu tại i). Ô trên chuỗi tối ưu ⇔ f + g − 1 = L; quan trọng ⇔ là ô **duy nhất** có giá trị f đó trong các ô trên chuỗi tối ưu. Subtask m, n ≤ 100: QHĐ bảng, thử bỏ từng ô. → [Lời giải](loi-giai/IMPPOS/IMPPOS.cpp)

### MHKM – Mua hàng khuyến mãi · HSG 2020, bài 4 · ★★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề MHKM](de-goc/MHKM.png)

</details>

n ≤ 500 loại hàng (giá x, giá trị y, số lượng z ≤ 100), tiền m ≤ 5·10^4; tối đa tổng giá trị + in số lượng mỗi loại (ưu tiên loại chỉ số nhỏ được mua nhiều nhất).
**Hướng giải:** **cái túi bị chặn**: tách nhị phân z thành gói 1, 2, 4, … ⇒ cái túi 0/1, O(m·Σ log z) ≈ 1,75·10^8. Truy vết: QHĐ theo loại từ n về 1 (`best[i][c]` = tối ưu dùng loại i..n với tiền c), rồi đi từ loại 1, chọn số lượng **lớn nhất** vẫn đạt tối ưu.

### XCLN – Xâu chung lớn nhất · HSG 2018, bài 3 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề XCLN](de-goc/XCLN.png)

</details>

Tìm xâu con chung **liên tiếp** toàn chữ số của X, Y (≤ 1000) có giá trị số lớn nhất.
**Hướng giải:** f[i][j] = độ dài đoạn chung toàn chữ số kết thúc tại (i, j). Đoạn càng dài giá trị càng lớn ⇒ chỉ xét đoạn **không kéo dài thêm được**; so sánh giá trị: bỏ số 0 đầu, so độ dài, rồi so từ điển. → [Lời giải](loi-giai/XCLN/XCLN.cpp)
