# Dạng 6. Quy hoạch động (8 bài)

**Vị trí trong đề:** bài 4–5 (bài phân loại). **Dấu hiệu:** "lớn nhất/nhỏ nhất/số cách" với các lựa chọn phụ thuộc nhau theo thứ tự; đường đi trên bảng chỉ sang phải/xuống; chọn đồ vật có giới hạn tiền/khối lượng.
**Kỹ thuật:** QHĐ theo tầng, cái túi (có truy vết), LIS O(n log n). QHĐ trên xâu (XCLN) xem ở [Dạng 3](dang-03-xau.md).
**Lý thuyết:** [Chương X](../phan-2-thuat-toan/cpp/10-quy-hoach-dong.md).

> **Mẹo đặc trưng đề Hà Nội:** bảng **rất lớn** (10^9) nhưng ít điểm đặc biệt ⇒ đường đi phải/xuống = **dãy con không giảm** ⇒ LIS O(k log k) (ROBOT4, IMPPOS).

Số bài `6.x` trùng với số thứ tự trong *Tập 2 – Đề thi HSG Tin Hà Nội theo dạng*; trong mỗi nhóm, bài xếp từ dễ đến khó.

---

### 6.1. MUAHANG – Mua hàng · HSG 2025, bài 5 · ★★★

![Đề MUAHANG](de-goc/MUAHANG.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

N quầy trên một hàng, quầy i bán sản phẩm A_i mất T_i phút, đi giữa 2 quầy kề mất 1 phút; mua đủ sản phẩm 1, 2, …, M theo thứ tự, thời gian nhỏ nhất.
**Hướng giải:** dp[i] = thời gian nhỏ nhất mua xong sản phẩm A_i tại quầy i = T_i + min (dp[j] + |i − j|) với A_j = A_i − 1. Bỏ trị tuyệt đối: quét trái→phải giữ min(dp[j] − j), phải→trái giữ min(dp[j] + j) ⇒ O(N).
Subtask M = 1: min T; N ≤ 2000: O(N²).

**Code:** [MUAHANG.cpp](loi-giai/MUAHANG/MUAHANG.cpp) (code trong sách)

</details>

### 6.2. ROBOT4 – Thử thách robot · HSG 2024, bài 4 · ★★★

![Đề ROBOT4](de-goc/ROBOT4.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Bảng ≤ 1000×1000, robot đi phải/xuống/chéo; Q ≤ 10^5 truy vấn X: tối đa số ô A mod K = X trên đường đi.
**Hướng giải:** tập ô đi qua được ⇔ hàng và cột không giảm ⇒ với mỗi số dư, LIS không giảm của cột (theo thứ tự hàng rồi cột). Tính trước cho mọi số dư (tổng NM ô), trả lời bằng tra cứu.
Subtask M = 1: đếm; M, N, K ≤ 300: QHĐ bảng cho mỗi X.

**Code:** [ROBOT4.cpp](loi-giai/ROBOT4/ROBOT4.cpp) (code trong sách), bản subtask: [ROBOT4_sub1.cpp](loi-giai/ROBOT4/ROBOT4_sub1.cpp), [ROBOT4_sub2.cpp](loi-giai/ROBOT4/ROBOT4_sub2.cpp), [ROBOT4_sub3.cpp](loi-giai/ROBOT4/ROBOT4_sub3.cpp)

</details>

### 6.3. MHKM – Mua hàng khuyến mãi · HSG 2020, bài 4 · ★★★

![Đề MHKM](de-goc/MHKM.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

n ≤ 500 loại hàng (giá x, giá trị y, số lượng z ≤ 100), tiền m ≤ 5·10^4; tối đa tổng giá trị + in số lượng mỗi loại (ưu tiên loại chỉ số nhỏ được mua nhiều nhất).
**Hướng giải:** **cái túi bị chặn**: tách nhị phân z thành gói 1, 2, 4, … ⇒ cái túi 0/1, O(m·Σ log z) ≈ 1,75·10^8. Truy vết: QHĐ theo loại từ n về 1 (`best[i][c]` = tối ưu dùng loại i..n với tiền c), rồi đi từ loại 1, chọn số lượng **lớn nhất** vẫn đạt tối ưu.

**Code:** [MHKM.cpp](loi-giai/MHKM/MHKM.cpp) (code trong sách) — có sửa lỗi trong code sách (xem các dòng ghi chú `sửa:`)

</details>

### 6.4. IMPPOS – Vị trí quan trọng · THT 2022 vòng CK, bài 3 · ★★★

![Đề IMPPOS](de-goc/IMPPOS.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Bảng 10^9×10^9, k ≤ 10^5 ô quà, đi phải/xuống. Đếm ô quà mà bỏ đi thì số quà tối đa giảm.
**Hướng giải:** LIS f[i] (kết thúc tại i), g[i] (bắt đầu tại i). Ô trên chuỗi tối ưu ⇔ f + g − 1 = L; quan trọng ⇔ là ô **duy nhất** có giá trị f đó trong các ô trên chuỗi tối ưu. Subtask m, n ≤ 100: QHĐ bảng, thử bỏ từng ô.

**Code:** [IMPPOS.cpp](loi-giai/IMPPOS/IMPPOS.cpp) (code trong sách)

</details>

### 6.5. TILE – Viên gạch · Chuyên Tin KHTN 2026, bài 3 · ★

![Đề TILE](de-goc/TILE.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Lát dải 1×N bằng gạch dài 1, 2, 3 có a, b, c màu; đếm số cách mod 998244853.
**Hướng giải:** f[i] = a·f[i−1] + b·f[i−2] + c·f[i−3], f[0] = 1. Chỉ cần giữ 3 giá trị gần nhất.

**Code:** [TILE.cpp](loi-giai/TILE/TILE.cpp) (code trong sách), bản subtask: [TILE_sub1.cpp](loi-giai/TILE/TILE_sub1.cpp) · [TILE.py](loi-giai/TILE/TILE.py) (code trong sách), bản subtask: [TILE_sub1.py](loi-giai/TILE/TILE_sub1.py)

</details>

### 6.6. DOANCON3 – Đoạn con 3 · THT 2024 vòng SK, bài 3 · ★★

![Đề DOANCON3](de-goc/DOANCON3.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Ba đoạn con liên tiếp không giao nhau có tổng lớn nhất.
**Hướng giải:** dp[i][k] = tổng lớn nhất khi xét i phần tử và chọn k đoạn; last[i][k] = tốt nhất khi đoạn thứ k kết thúc tại i (nối tiếp đoạn cũ hoặc mở đoạn mới). O(3n).

**Code:** [DOANCON3.cpp](loi-giai/DOANCON3/DOANCON3.cpp) (code trong sách), bản subtask: [DOANCON3_sub1.cpp](loi-giai/DOANCON3/DOANCON3_sub1.cpp) — có sửa lỗi trong code sách (xem các dòng ghi chú `sửa:`)

</details>

### 6.7. HCN5 – Hình chữ nhật 5 · Chuyên Tin KHTN 2025, bài 4 · ★★★

![Đề HCN5](de-goc/HCN5.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Dãy con giảm dài nhất theo thứ tự (diện tích, chiều dài).
**Hướng giải:** nén mỗi hình thành hạng theo (diện tích, chiều dài) giảm dần, rồi tìm dãy con tăng nghiêm ngặt dài nhất của hạng bằng tìm kiếm nhị phân. O(N log N).

**Code:** [HCN5.cpp](loi-giai/HCN5/HCN5.cpp) (code trong sách)

</details>

### 6.8. NGHT – Quân mã · Chuyên Tin KHTN 2026, bài 5 · ★★★

![Đề NGHT](de-goc/NGHT.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Đặt nhiều quân mã nhất trên bàn 4×n (có ô cấm) không ăn nhau, và đếm số cách.
**Hướng giải:** QHĐ trạng thái: mỗi cột là mask 4 bit; trạng thái là mask hai cột trước. Mỗi trạng thái lưu (số quân lớn nhất, số cách). O(n·16³).

**Code:** [NGHT.cpp](loi-giai/NGHT/NGHT.cpp) (code trong sách), bản subtask: [NGHT_sub1.cpp](loi-giai/NGHT/NGHT_sub1.cpp) · [NGHT.py](loi-giai/NGHT/NGHT.py) (code trong sách), bản subtask: [NGHT_sub1.py](loi-giai/NGHT/NGHT_sub1.py) — có sửa lỗi trong code sách (xem các dòng ghi chú `sửa:`)

</details>
