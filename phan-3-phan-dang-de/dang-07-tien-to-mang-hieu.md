# Dạng 7. Tổng tiền tố – mảng hiệu – mảng hậu tố (8 bài)

**Vị trí:** bài 3–4 (năm nào cũng có ít nhất một bài). **Dấu hiệu:** tổng/đếm trên **đoạn con** hoặc **hình chữ nhật con**; nhiều thao tác "tăng đoạn"; "bắt đầu từ ngày T" (hậu tố); đếm đoạn có tổng = 0.
**Lý thuyết:** [Chương 5](../phan-2-thuat-toan/05-doan-con.md), [Chương 6](../phan-2-thuat-toan/06-bang-con.md).

---

### TL – Triển lãm · HSG 2023, bài 4 · ★★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề TL](de-goc/TL.png)

</details>

Chọn tập tranh (kích thước A ≤ 10^15, giá B) tối đa S − (Amax − Amin), n ≤ 5·10^5.
**Hướng giải:** sort theo A; chọn i..j thì lấy hết tranh ở giữa. H = (P[j] − A[j]) + (A[i] − P[i−1]) ⇒ duyệt j, giữ max theo i. Subtask: n ≤ 16 vét tập con; n ≤ 5000 duyệt cặp. → [Lời giải](loi-giai/TL/TL.cpp)

### CHIAMANG – Chia mảng · THT 2022 vòng SK, bài 3 · ★★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề CHIAMANG](de-goc/CHIAMANG.png)

</details>

Đếm đoạn con [l, r] "cân bằng": tồn tại x để tổng [l..x] = tổng [x..r] = 0 (phần tử x dùng chung).
**Hướng giải:** với tiền tố P: điều kiện ⇔ ∃x ∈ [l, r]: P[x] = P[l−1] **và** P[x−1] = P[r].
Subtask N ≤ 5000 (80%): cố định l, duyệt r tăng dần; mỗi khi gặp x với P[x] = P[l−1] thì thêm P[x−1] vào một `set`/đánh dấu; r hợp lệ nếu P[r] thuộc tập đó ⇒ O(N² log N). Đầy đủ cần đếm theo từng cặp giá trị với map + tránh đếm trùng.

### VNI – Cổ phiếu VNI · HSG 2022, bài 5 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề VNI](de-goc/VNI.png)

</details>

Mỗi ngày mua 1 cổ phiếu hoặc bán bao nhiêu tùy ý; Q truy vấn: lãi tối đa nếu bắt đầu từ ngày T.
**Hướng giải:** lãi mỗi ngày i = sufMax[i] − A[i] (độc lập với T!) ⇒ đáp án = tổng hậu tố từ T. O(N + Q). → [Lời giải](loi-giai/VNI/VNI.cpp)

### ITABLE1 – Tăng bảng · HSG 2021, bài 4 · ★★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề ITABLE1](de-goc/ITABLE1.png)

</details>

Bảng N×N (N ≤ 5000), T thao tác "tăng hình nón" (1,2,3,…,3,2,1) trên một đoạn của hàng/cột, Q truy vấn điểm.
**Hướng giải:** A(u,v) = đóng góp thao tác hàng u tại v + đóng góp thao tác cột v tại u. Xử lý offline từng hàng/cột có truy vấn: hình nón = 2 đoạn cấp số cộng ⇒ mảng hiệu cho hệ số và hằng số. Không lưu cả bảng (200 MB). → [Lời giải](loi-giai/ITABLE1/ITABLE1.cpp)

### DCB – Đoạn cân bằng · THT 2021 vòng SK, bài 2 · ★★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề DCB](de-goc/DCB.png)

</details>

Với mỗi phần tử, đếm số đoạn tổng 0 chứa nó (n ≤ 10^5).
**Hướng giải:** đoạn (l, r] tổng 0 ⇔ P[l] = P[r]. cnt(i) = Σ_v Left[v]·Right[v]; khi i tăng chỉ một chỉ số chuyển từ Right sang Left ⇒ cập nhật O(1). Subtask: O(n³) → O(n²). → [Lời giải](loi-giai/DCB/DCB.cpp)

### BDKH – Biến đổi khí hậu · HSG 2019, bài 2 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề BDKH](de-goc/BDKH.png)

</details>

n tác động: vị trí L..R lần lượt +X, −X, +X…; hỏi độ cao m vị trí (m, n ≤ 1000, tọa độ ≤ 10^9).
**Hướng giải:** O(m·n): với mỗi vị trí p và tác động có L ≤ p ≤ R, cộng X nếu (p − L) chẵn, trừ nếu lẻ. (Nếu m, n lớn: mảng hiệu tách theo tính chẵn lẻ + nén tọa độ.)

### DUONGBANG – Xây dựng đường băng · HSG 2017, bài 4 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề DUONGBANG](de-goc/DUONGBANG.png)

</details>

Bản đồ ≤ 500×500, chọn hình chữ nhật dài ≥ d rộng ≥ r, chi phí Σ|a − h| nhỏ nhất.
**Hướng giải:** chi phí không âm ⇒ chỉ xét đúng d×r và r×d. Tiền tố 2D của |a − h|. → [Lời giải](loi-giai/DUONGBANG/DUONGBANG.cpp)

### DIEMTHUONG – Điểm thưởng · HSG 2016, bài 2 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề DIEMTHUONG](de-goc/DIEMTHUONG.png)

</details>

In max(a1..ak) với mọi k. **Hướng giải:** max tiền tố O(n).
