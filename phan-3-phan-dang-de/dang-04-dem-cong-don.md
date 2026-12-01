# Dạng 4. Đếm, mảng cộng dồn, mảng hiệu, hai con trỏ (11 bài)

**Vị trí trong đề:** bài 2–4 (năm nào cũng có ít nhất một bài). **Dấu hiệu:** đếm số lần xuất hiện, cặp có tổng/hiệu cho trước; tổng/đếm trên **đoạn con** hoặc **hình chữ nhật con**; nhiều thao tác "tăng đoạn"; đếm đoạn có tổng = 0.
**Kỹ thuật:** mảng đếm (giá trị ≤ 10^6) hoặc map/sort (giá trị lớn); tổng tiền tố 1D/2D; mảng hiệu; hai con trỏ.
**Lý thuyết:** [Chương IV](../phan-2-thuat-toan/cpp/04-mang-dem-map.md), [Chương V](../phan-2-thuat-toan/cpp/05-doan-con.md), [Chương VI](../phan-2-thuat-toan/cpp/06-bang-con.md), [Chương XIV](../phan-2-thuat-toan/cpp/14-ctdl-nang-cao.md) (DD).

Số bài `4.x` trùng với số thứ tự trong *Tập 2 – Đề thi HSG Tin Hà Nội theo dạng*; trong mỗi nhóm, bài xếp từ dễ đến khó.

| Nhóm | Bài |
|---|---|
| **4a.** Mảng đếm – đánh dấu – map | CHUDE (4.1), TANGQUA (4.2), TAMBIA (4.3), BONUS2 (4.10) |
| **4b.** Cộng dồn – mảng hiệu – hai con trỏ | BDKH (4.4), TROCHOI2 (4.5), DUONGBANG (4.6), CHIAMANG (4.7), DCB (4.8), ITABLE1 (4.9), DD (4.11) |

---

## 4a. Mảng đếm – đánh dấu – map

### 4.1. CHUDE – Chủ đề · HSG 2020, bài 2 · ★

![Đề CHUDE](de-goc/CHUDE.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Đếm số giá trị khác nhau trong dãy n ≤ 10^6 số (≤ 10^6).
**Hướng giải:** mảng `bool seen[10^6+1]`, hoặc `sort + unique`.

</details>

### 4.2. TANGQUA – Tặng quà · HSG 2018, bài 2 · ★

![Đề TANGQUA](de-goc/TANGQUA.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

n ≤ 10^6 số đôi một khác nhau, |a| ≤ 10^5; đếm cặp có tổng 0.
**Hướng giải:** đánh dấu `has[a + 10^5]`, đếm x > 0 có cả x và −x. Lời giải: [Phần 1 – Bài 4](../phan-1-kien-thuc/cpp/04-mang-vector-struct.md).

</details>

### 4.3. TAMBIA – Trò chơi với tấm bìa · HSG 2018, bài 4 · ★

![Đề TAMBIA](de-goc/TAMBIA.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Bảng ≤ 300×300; lật một số thì mọi tấm cùng số bị lật; ≤ k lần lật, tối đa số tấm.
**Hướng giải:** đếm tần suất từng giá trị, sort giảm, cộng k tần suất lớn nhất. Lời giải: [Phần 1 – Bài 6](../phan-1-kien-thuc/cpp/06-thu-vien-stl.md).

</details>

### 4.10. BONUS2 – Phần thưởng · THT 2022 vòng CK, bài 2 · ★★

![Đề BONUS2](de-goc/BONUS2.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Bàn cờ N×N (N ≤ 10^9), K ≤ 10^6 ô thưởng. Đặt quân Mã ở ô không thưởng để tổng thưởng bị khống chế lớn nhất.
**Hướng giải:** đảo chiều: mỗi ô thưởng cộng giá trị vào 8 ô Mã có thể đứng; gom theo ô bằng sort (8·10^6 phần tử), loại ô có thưởng, lấy max. → [Lời giải](loi-giai/BONUS2/BONUS2.cpp)

</details>

## 4b. Cộng dồn – mảng hiệu – hai con trỏ

### 4.4. BDKH – Biến đổi khí hậu · HSG 2019, bài 2 · ★

![Đề BDKH](de-goc/BDKH.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

n tác động: vị trí L..R lần lượt +X, −X, +X…; hỏi độ cao m vị trí (m, n ≤ 1000, tọa độ ≤ 10^9).
**Hướng giải:** O(m·n): với mỗi vị trí p và tác động có L ≤ p ≤ R, cộng X nếu (p − L) chẵn, trừ nếu lẻ. (Nếu m, n lớn: mảng hiệu tách theo tính chẵn lẻ + nén tọa độ.)

</details>

### 4.5. TROCHOI2 – Trò chơi 2 · Chuyên Tin ĐHSP 2024, bài 3 · ★★

![Đề TROCHOI2](de-goc/TROCHOI2.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Dãy dương n ≤ 10^6; tìm k nhỏ nhất để **mọi** đoạn dài k có tổng ≥ m.
**Hướng giải:** số dương ⇒ k thỏa thì k+1 thỏa ⇒ chặt nhị phân k; check bằng tiền tố O(n). Subtask n ≤ 5000: thử từng k. → [Lời giải](loi-giai/TROCHOI2/TROCHOI2.cpp)

</details>

### 4.6. DUONGBANG – Xây dựng đường băng · HSG 2017, bài 4 · ★★

![Đề DUONGBANG](de-goc/DUONGBANG.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Bản đồ ≤ 500×500, chọn hình chữ nhật dài ≥ d rộng ≥ r, chi phí Σ|a − h| nhỏ nhất.
**Hướng giải:** chi phí không âm ⇒ chỉ xét đúng d×r và r×d. Tiền tố 2D của |a − h|. → [Lời giải](loi-giai/DUONGBANG/DUONGBANG.cpp)

</details>

### 4.7. CHIAMANG – Chia mảng · THT 2022 vòng SK, bài 3 · ★★★

![Đề CHIAMANG](de-goc/CHIAMANG.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Đếm đoạn con [l, r] "cân bằng": tồn tại x để tổng [l..x] = tổng [x..r] = 0 (phần tử x dùng chung).
**Hướng giải:** với tiền tố P: điều kiện ⇔ ∃x ∈ [l, r]: P[x] = P[l−1] **và** P[x−1] = P[r].
Subtask N ≤ 5000 (80%): cố định l, duyệt r tăng dần; mỗi khi gặp x với P[x] = P[l−1] thì thêm P[x−1] vào một `set`/đánh dấu; r hợp lệ nếu P[r] thuộc tập đó ⇒ O(N² log N). Đầy đủ cần đếm theo từng cặp giá trị với map + tránh đếm trùng.

</details>

### 4.8. DCB – Đoạn cân bằng · THT 2021 vòng SK, bài 2 · ★★★

![Đề DCB](de-goc/DCB.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Với mỗi phần tử, đếm số đoạn tổng 0 chứa nó (n ≤ 10^5).
**Hướng giải:** đoạn (l, r] tổng 0 ⇔ P[l] = P[r]. cnt(i) = Σ_v Left[v]·Right[v]; khi i tăng chỉ một chỉ số chuyển từ Right sang Left ⇒ cập nhật O(1). Subtask: O(n³) → O(n²). → [Lời giải](loi-giai/DCB/DCB.cpp)

</details>

### 4.9. ITABLE1 – Tăng bảng · HSG 2021, bài 4 · ★★★

![Đề ITABLE1](de-goc/ITABLE1.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Bảng N×N (N ≤ 5000), T thao tác "tăng hình nón" (1,2,3,…,3,2,1) trên một đoạn của hàng/cột, Q truy vấn điểm.
**Hướng giải:** A(u,v) = đóng góp thao tác hàng u tại v + đóng góp thao tác cột v tại u. Xử lý offline từng hàng/cột có truy vấn: hình nón = 2 đoạn cấp số cộng ⇒ mảng hiệu cho hệ số và hằng số. Không lưu cả bảng (200 MB). → [Lời giải](loi-giai/ITABLE1/ITABLE1.cpp)

</details>

### 4.11. DD – Dãy đẹp · HSG 2023, bài 5 · ★★★

![Đề DD](de-goc/DD.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Đếm đoạn con liên tiếp mà sau khi sắp xếp là các số nguyên liên tiếp (n ≤ 10^5, 1 ≤ a_i ≤ n).
**Subtask n ≤ 200 / 2000:** cố định l, tăng r, duy trì max, min và mảng đánh dấu trùng; đoạn đẹp ⇔ không trùng **và** max − min = r − l ⇒ O(n²).
**Đầy đủ:** duyệt r, với mọi l hợp lệ (sau lần trùng gần nhất) giữ f(l) = max − min − (r − l) ≥ 0; cập nhật max/min bằng ngăn xếp đơn điệu + segment tree cộng đoạn, đếm số vị trí f = 0 (min và số lượng min).

</details>
