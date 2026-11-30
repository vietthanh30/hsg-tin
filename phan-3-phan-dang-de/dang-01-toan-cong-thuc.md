# Dạng 1. Toán – công thức – đếm (12 bài)

**Vị trí trong đề:** gần như luôn là **bài 1** (5 điểm). **Dấu hiệu:** dữ liệu là vài số nguyên tới 10^9 – 10^18, không có mảng.
**Kỹ thuật:** công thức O(1), đếm phần bù, duyệt một biến + đếm biến kia, cẩn thận tràn số.
**Lý thuyết:** [Chương 3](../phan-2-thuat-toan/03-cong-thuc-toan-hoc.md), [Chương 8](../phan-2-thuat-toan/08-to-hop.md), [Phần 1 – Bài 2](../phan-1-kien-thuc/02-kieu-du-lieu-va-tran-so.md).

> **Bẫy chung:** tràn `int`; dùng `double` cho số nguyên lớn; quên trường hợp "không tồn tại" (−1).

---

### CATHINH – Cắt hình · HSG 2025, bài 1 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề CATHINH](de-goc/CATHINH.png)

</details>

Tờ giấy M×N, cắt hình vuông K×K nhiều nhất, hỏi diện tích thừa nhỏ nhất (≤ 10^9).
**Hướng giải:** số hình cắt được = (M/K)·(N/K) ⇒ thừa = M·N − (M/K)(N/K)·K². Mọi biến `long long`. → [Lời giải](loi-giai/CATHINH/CATHINH.cpp)

### HOAHOC – Hóa học · HSG 2024, bài 1 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề HOAHOC](de-goc/HOAHOC.png)

</details>

3Fe + 2O₂ → Fe₃O₄, biết số mol A, B ≤ 10^18, in phần nguyên số mol sản phẩm.
**Hướng giải:** chất nào hết trước quyết định: min(A/3, B/2). → [Lời giải](loi-giai/HOAHOC/HOAHOC.cpp)

### TG2 – Thời gian · HSG 2023, bài 1 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề TG2](de-goc/TG2.png)

</details>

Thi bắt đầu 8:00, thí sinh i làm T_i phút; in giờ kết thúc dạng `hh:mm`.
**Hướng giải:** tổng phút = 480 + T_i, `printf("%02d:%02d")`. → [Lời giải](loi-giai/TG2/TG2.cpp)

### EGGS – Đếm trứng · THT 2021 vòng SK, bài 1 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề EGGS](de-goc/EGGS.png)

</details>

n khay × 12 quả, n ≤ 10^9. **Hướng giải:** `long long` n·12.

### DRB – Đua robot · HSG 2022, bài 1 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề DRB](de-goc/DRB.png)

</details>

Hai robot chuyển động cùng chiều từ S1, S2 với vận tốc V1, V2; phần nguyên thời gian gặp nhau hoặc −1.
**Hướng giải:** robot phía sau phải nhanh hơn: nếu S1 < S2 và V1 > V2 thì t = (S2 − S1)/(V1 − V2) (chia nguyên); đối xứng nếu S2 < S1; còn lại −1. Không dùng số thực. (Lời giải mẫu trong [Phần 1 – Bài 2](../phan-1-kien-thuc/02-kieu-du-lieu-va-tran-so.md).)

### TBG – Tải bài giảng · HSG 2022, bài 3 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề TBG](de-goc/TBG.png)

</details>

Video Z giây, cần X MB/giây, mạng tải Y MB/giây (Y < X). Chờ T0 giây ít nhất để xem liên tục.
**Hướng giải:** điều kiện tại giây t: (T0 + t)·Y ≥ t·X, chặt nhất ở t = Z ⇒ T0 = ⌈Z(X − Y)/Y⌉. Subtask 80% (≤ 100) có thể thử T0 tăng dần và mô phỏng.

### EVENPAIR – Cặp số chẵn · THT 2022 vòng CK, bài 1 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề EVENPAIR](de-goc/EVENPAIR.png)

</details>

Đếm cặp 1 ≤ A ≤ B ≤ N (N ≤ 10^9) có A·B chẵn.
**Hướng giải:** phần bù: N(N+1)/2 − o(o+1)/2, o = ⌈N/2⌉ số lẻ. → [Lời giải](loi-giai/EVENPAIR/EVENPAIR.cpp)

### TONGCS1 – Tổng các chữ số · Cầu Giấy 2020, bài 2 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề TONGCS1](de-goc/TONGCS1.png)

</details>

Tìm x nhỏ nhất có tổng chữ số bằng tổng chữ số của n.
**Hướng giải:** ít chữ số nhất ⇒ nhiều chữ số 9 nhất; chữ số đầu là s mod 9 (nếu khác 0) rồi ⌊s/9⌋ chữ số 9. → [Lời giải](loi-giai/TONGCS1/TONGCS1.cpp)

### CAPSO2 – Đếm các cặp số · Cầu Giấy 2020, bài 1 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề CAPSO2](de-goc/CAPSO2.png)

</details>

Đếm (x ≤ y) với a ≤ xy ≤ b, c ≤ 2(x+y) ≤ d (≤ 10^9).
**Hướng giải:** x ≤ √b ≈ 31623; với mỗi x, y nằm trong đoạn [max(x, ⌈a/x⌉, ⌈c/2⌉ − x), min(⌊b/x⌋, ⌊d/2⌋ − x)]. → [Lời giải](loi-giai/CAPSO2/CAPSO2.cpp)

### CAPSO1 – Cặp số · HSG 2019, bài 1 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề CAPSO1](de-goc/CAPSO1.png)

</details>

Đếm (x, y) với a ≤ x², y³ ≤ b và |x² − y³| ≤ k.
**Hướng giải:** y³ ≤ 10^9 ⇒ y ≤ 1000: duyệt y, x² phải thuộc [max(a, y³ − k), min(b, y³ + k)] ⇒ đếm x bằng `isqrt(hi) − isqrt(lo − 1)`. Chú ý lo có thể ≤ 0.

### HONSO – Hỗn số · THT 2022 vòng SK, bài 1 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề HONSO](de-goc/HONSO.png)

</details>

Từ 3 số nguyên tạo hỗn số a b/c (c ≠ 0) lớn nhất.
**Hướng giải:** thử 6 hoán vị, giá trị (a·c + b)/c, so sánh bằng nhân chéo (đưa mẫu về dương, dùng `__int128`). Lời giải mẫu: [Phần 1 – Bài 6](../phan-1-kien-thuc/06-thu-vien-stl.md).

### PUZZLE – Ghép hình · THT 2021 vòng CK, bài 1 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề PUZZLE](de-goc/PUZZLE.png)

</details>

Ghép 3 hình chữ nhật thành hình chữ nhật lớn (không chồng), in ⌊đường chéo⌋ lớn nhất hoặc −1.
**Hướng giải:** vét: 3! thứ tự × 2³ cách xoay × 2 kiểu ghép: (1) cả 3 xếp thành hàng cùng chiều cao; (2) hai hình xếp chồng cùng chiều rộng, đặt cạnh hình thứ ba có chiều cao bằng tổng. Cạnh tới 2·10^9 ⇒ cạnh lớn tới 6·10^9, bình phương tới 7,2·10^19 > `long long` ⇒ `__int128`/`unsigned long long` + căn nguyên hiệu chỉnh.
