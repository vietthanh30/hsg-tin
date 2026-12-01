# Dạng 2. Số học và chữ số (14 bài)

**Vị trí trong đề:** bài 1–2, đôi khi bài 3. **Dấu hiệu:** ước, bội, UCLN, nguyên tố, chính phương, số dư, phương trình nghiệm nguyên; tách/ghép chữ số của một số.
**Kỹ thuật:** duyệt tới √n, sàng (Eratosthenes / số ước / SPF), phân tích TSNT, Euclid (mở rộng), tách chữ số, sinh số.
**Lý thuyết:** [Chương VII](../phan-2-thuat-toan/cpp/07-so-hoc.md), [Chương III](../phan-2-thuat-toan/cpp/03-cong-thuc-toan-hoc.md), [Chương II](../phan-2-thuat-toan/cpp/02-xu-ly-so-lon.md).

> **Bí quyết:** bài số học "khó" thường có **một nhận xét toán** làm bài toán trở nên đơn giản (TONGLN1, UOCCHUNG, TIMSO3, GROBOT). Thử tay với số nhỏ, viết vét cạn in ra kết quả để đoán quy luật.

Số bài `2.x` trùng với số thứ tự trong *Tập 2 – Đề thi HSG Tin Hà Nội theo dạng*; trong mỗi nhóm, bài xếp từ dễ đến khó.

| Nhóm | Bài |
|---|---|
| **2a.** Chữ số – sinh số – số lớn | TONGCS1 (2.1), TIMSO6 (2.3), MQSO (2.4), KCSD (2.9) |
| **2b.** Ước – nguyên tố – sàng | TSDB (2.2), DEMSO (2.5), UOCCHUNG (2.6), TONGLN1 (2.7), TAOSO (2.8), TIMSO3 (2.12), GROBOT (2.14) |
| **2c.** Đếm cặp số – phương trình | CAPSO1 (2.10), CAPSO2 (2.11), PHUONGTRINH (2.13) |

---

## 2a. Chữ số – sinh số – số lớn

### 2.1. TONGCS1 – Tổng các chữ số · Cầu Giấy 2020, bài 2 · ★

![Đề TONGCS1](de-goc/TONGCS1.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Tìm x nhỏ nhất có tổng chữ số bằng tổng chữ số của n.
**Hướng giải:** ít chữ số nhất ⇒ nhiều chữ số 9 nhất; chữ số đầu là s mod 9 (nếu khác 0) rồi ⌊s/9⌋ chữ số 9. → [Lời giải](loi-giai/TONGCS1/TONGCS1.cpp)

</details>

### 2.3. TIMSO6 – Tìm số 6 · Chuyên Tin ĐHSP 2024, bài 4 · ★★

![Đề TIMSO6](de-goc/TIMSO6.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

T ≤ 10^6 truy vấn: số x ≤ a lớn nhất có các chữ số tăng nghiêm ngặt.
**Hướng giải:** chỉ có 511 số như vậy (tập con của {1..9}) + số 0 ⇒ sinh bằng bitmask, sort, `upper_bound − 1`. → [Lời giải](loi-giai/TIMSO6/TIMSO6.cpp)

</details>

### 2.4. MQSO – Máy quét số · Chuyên Tin ĐHSP 2024, bài 2 · ★

![Đề MQSO](de-goc/MQSO.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Đếm số ≤ n (≤ 10^7) không chứa chữ số hỏng.
**Hướng giải:** duyệt mọi số, tách chữ số (~8·10^7 phép). Nâng cao (n ≤ 10^18): đếm theo từng chữ số (digit DP). Chú ý dòng chữ số hỏng có thể rỗng. → [Lời giải](loi-giai/MQSO/MQSO.cpp)

</details>

### 2.9. KCSD – Tìm k chữ số đầu · HSG 2020, bài 1 · ★★

![Đề KCSD](de-goc/KCSD.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

k (≤ 18) chữ số đầu của n! với n ≤ 1000.
**Hướng giải:** nhân số lớn (mảng chữ số) với số nhỏ, n lần; 1000! có 2568 chữ số. (Cách khác: dùng `long double` giữ ~18 chữ số đầu — dễ sai số, không khuyến khích.) → [Lời giải](loi-giai/KCSD/KCSD.cpp)

</details>

## 2b. Ước – nguyên tố – sàng

### 2.2. TSDB – Tìm số đặc biệt · HSG 2018, bài 1 · ★

![Đề TSDB](de-goc/TSDB.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Số đặc biệt: tổng bình phương các chữ số là số nguyên tố. Tìm số đặc biệt nhỏ nhất > n.
**Hướng giải:** duyệt n+1, n+2, … (số đặc biệt rất dày nên dừng nhanh); tổng ≤ 81·10 nên kiểm tra nguyên tố rất nhanh.

</details>

### 2.5. DEMSO – Đếm số · HSG 2017, bài 1 · ★

![Đề DEMSO](de-goc/DEMSO.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Đếm số trong [1, n] (n ≤ 10^5) có đúng k ước.
**Hướng giải:** sàng số ước O(n log n). → [Lời giải](loi-giai/DEMSO/DEMSO.cpp)

</details>

### 2.6. UOCCHUNG – Ước chung · HSG 2024, bài 2 · ★

![Đề UOCCHUNG](de-goc/UOCCHUNG.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Ước chung lớn thứ hai của A, B ≤ 10^12 (hoặc −1).
**Hướng giải:** g = gcd(A,B); đáp án g/p với p là ước nguyên tố nhỏ nhất của g; g = 1 ⇒ −1. → [Lời giải](loi-giai/UOCCHUNG/UOCCHUNG.cpp)

</details>

### 2.7. TONGLN1 – Tổng lớn nhất · Chuyên Tin ĐHSP 2024, bài 1 · ★★

![Đề TONGLN1](de-goc/TONGLN1.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Tìm m lớn nhất (1 ≤ m < n−1) làm gcd(m, n) + m lớn nhất, n ≤ 10^14.
**Nhận xét:** gcd(m,n) | (n − m) ⇒ gcd + m ≤ n, đạt khi m = n − d với d | n. m lớn nhất ⇒ d = ước nguyên tố nhỏ nhất p ⇒ **m = n − p**; n nguyên tố ⇒ m = n − 2. Tìm p bằng duyệt tới √n = 10^7.
Subtask n ≤ 10^4: thử mọi m. → [Lời giải](loi-giai/TONGLN1/TONGLN1.cpp)

</details>

### 2.8. TAOSO – Tạo số · HSG 2015, bài 3 · ★★

![Đề TAOSO](de-goc/TAOSO.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Phân tích t ≤ 10^9 thành tích các số nguyên tố, ghép các thừa số (theo thứ tự tùy ý) để được số lớn nhất.
**Hướng giải:** phân tích TSNT O(√t), sắp xếp các xâu theo `a + b > b + a`, nối lại. → [Lời giải](loi-giai/TAOSO/TAOSO.cpp)

</details>

### 2.12. TIMSO3 – Tìm số · THT 2022 vòng SK, bài 2 · ★★

![Đề TIMSO3](de-goc/TIMSO3.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Đếm Y ≤ N (≤ 10^18) để X·Y chính phương (X ≤ 10^9).
**Hướng giải:** X = q²·f (f là tích các thừa số nguyên tố mũ lẻ) ⇒ Y = f·k² ⇒ đáp án ⌊√(N/f)⌋ (căn chính xác!). Subtask N < 10^6: thử mọi Y. → [Lời giải](loi-giai/TIMSO3/TIMSO3.cpp)

</details>

### 2.14. GROBOT – Robot tặng quà · THT 2021 vòng CK, bài 2 · ★★★

![Đề GROBOT](de-goc/GROBOT.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Chọn bước nhảy d > 1, robot từ 0 tới được a ⇔ d | a. Tối đa số bạn được quà (T bộ test, tổng n ≤ 10^6, |a| ≤ 10^6).
**Hướng giải:** chỉ cần xét d nguyên tố (ước nguyên tố của d cũng chia hết a). Sàng SPF một lần, mỗi |a| ≠ 0 tăng `cnt[p]` cho từng ước nguyên tố phân biệt; đáp án = (#a = 0) + max cnt. Nhớ dọn `cnt` sau mỗi test (chỉ dọn những p đã dùng). → [Lời giải](loi-giai/GROBOT/GROBOT.cpp)

</details>

## 2c. Đếm cặp số – phương trình

### 2.10. CAPSO1 – Cặp số · HSG 2019, bài 1 · ★★

![Đề CAPSO1](de-goc/CAPSO1.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Đếm (x, y) với a ≤ x², y³ ≤ b và |x² − y³| ≤ k.
**Hướng giải:** y³ ≤ 10^9 ⇒ y ≤ 1000: duyệt y, x² phải thuộc [max(a, y³ − k), min(b, y³ + k)] ⇒ đếm x bằng `isqrt(hi) − isqrt(lo − 1)`. Chú ý lo có thể ≤ 0.

</details>

### 2.11. CAPSO2 – Đếm các cặp số · Cầu Giấy 2020, bài 1 · ★★

![Đề CAPSO2](de-goc/CAPSO2.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Đếm (x ≤ y) với a ≤ xy ≤ b, c ≤ 2(x+y) ≤ d (≤ 10^9).
**Hướng giải:** x ≤ √b ≈ 31623; với mỗi x, y nằm trong đoạn [max(x, ⌈a/x⌉, ⌈c/2⌉ − x), min(⌊b/x⌋, ⌊d/2⌋ − x)]. → [Lời giải](loi-giai/CAPSO2/CAPSO2.cpp)

</details>

### 2.13. PHUONGTRINH – Phương trình · HSG 2015, bài 1 · ★★★

![Đề PHUONGTRINH](de-goc/PHUONGTRINH.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Đếm nghiệm nguyên dương của ax + by = c (≤ 10^9).
**Hướng giải:** duyệt x tới c/a chỉ được subtask. Đầy đủ: g = gcd(a,b), c không chia hết g ⇒ 0. Chia cho g; x ≡ c·a⁻¹ (mod b) bằng **Euclid mở rộng**; x0 = nghiệm dương nhỏ nhất, nghiệm x = x0 + t·b, cần a·x < c ⇒ đếm t. → [Lời giải](loi-giai/PHUONGTRINH/PHUONGTRINH.cpp)

</details>
