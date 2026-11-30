# Dạng 2. Số học (10 bài)

**Vị trí:** bài 1–2, đôi khi bài 3. **Dấu hiệu:** ước, bội, UCLN, nguyên tố, chính phương, số dư, phương trình nghiệm nguyên.
**Kỹ thuật:** duyệt tới √n, sàng (Eratosthenes / số ước / SPF), phân tích TSNT, Euclid (mở rộng), lấy dư.
**Lý thuyết:** [Chương 7](../phan-2-thuat-toan/07-so-hoc.md).

> **Bí quyết:** bài số học "khó" thường có **một nhận xét toán** làm bài toán trở nên đơn giản (TONGLN1, UOCCHUNG, TIMSO3, GROBOT). Thử tay với số nhỏ, viết vét cạn in ra kết quả để đoán quy luật.

---

### TONGLN1 – Tổng lớn nhất · Chuyên Tin ĐHSP 2024, bài 1 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề TONGLN1](de-goc/TONGLN1.png)

</details>

Tìm m lớn nhất (1 ≤ m < n−1) làm gcd(m, n) + m lớn nhất, n ≤ 10^14.
**Nhận xét:** gcd(m,n) | (n − m) ⇒ gcd + m ≤ n, đạt khi m = n − d với d | n. m lớn nhất ⇒ d = ước nguyên tố nhỏ nhất p ⇒ **m = n − p**; n nguyên tố ⇒ m = n − 2. Tìm p bằng duyệt tới √n = 10^7.
Subtask n ≤ 10^4: thử mọi m. → [Lời giải](loi-giai/TONGLN1/TONGLN1.cpp)

### UOCCHUNG – Ước chung · HSG 2024, bài 2 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề UOCCHUNG](de-goc/UOCCHUNG.png)

</details>

Ước chung lớn thứ hai của A, B ≤ 10^12 (hoặc −1).
**Hướng giải:** g = gcd(A,B); đáp án g/p với p là ước nguyên tố nhỏ nhất của g; g = 1 ⇒ −1. → [Lời giải](loi-giai/UOCCHUNG/UOCCHUNG.cpp)

### TIMSO3 – Tìm số · THT 2022 vòng SK, bài 2 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề TIMSO3](de-goc/TIMSO3.png)

</details>

Đếm Y ≤ N (≤ 10^18) để X·Y chính phương (X ≤ 10^9).
**Hướng giải:** X = q²·f (f là tích các thừa số nguyên tố mũ lẻ) ⇒ Y = f·k² ⇒ đáp án ⌊√(N/f)⌋ (căn chính xác!). Subtask N < 10^6: thử mọi Y. → [Lời giải](loi-giai/TIMSO3/TIMSO3.cpp)

### GROBOT – Robot tặng quà · THT 2021 vòng CK, bài 2 · ★★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề GROBOT](de-goc/GROBOT.png)

</details>

Chọn bước nhảy d > 1, robot từ 0 tới được a ⇔ d | a. Tối đa số bạn được quà (T bộ test, tổng n ≤ 10^6, |a| ≤ 10^6).
**Hướng giải:** chỉ cần xét d nguyên tố (ước nguyên tố của d cũng chia hết a). Sàng SPF một lần, mỗi |a| ≠ 0 tăng `cnt[p]` cho từng ước nguyên tố phân biệt; đáp án = (#a = 0) + max cnt. Nhớ dọn `cnt` sau mỗi test (chỉ dọn những p đã dùng). → [Lời giải](loi-giai/GROBOT/GROBOT.cpp)

### SNTLN – Số nguyên tố lớn nhất · HSG 2020, bài 3 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề SNTLN](de-goc/SNTLN.png)

</details>

Tìm số nguyên tố lớn nhất (< 10^5) tạo bởi một xâu con liên tiếp trong T.
**Hướng giải:** sàng tới 10^5; với mỗi vị trí, ghép tối đa 5 chữ số liên tiếp, kiểm tra. → [Lời giải](loi-giai/SNTLN/SNTLN.cpp)

### TSDB – Tìm số đặc biệt · HSG 2018, bài 1 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề TSDB](de-goc/TSDB.png)

</details>

Số đặc biệt: tổng bình phương các chữ số là số nguyên tố. Tìm số đặc biệt nhỏ nhất > n.
**Hướng giải:** duyệt n+1, n+2, … (số đặc biệt rất dày nên dừng nhanh); tổng ≤ 81·10 nên kiểm tra nguyên tố rất nhanh.

### DEMSO – Đếm số · HSG 2017, bài 1 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề DEMSO](de-goc/DEMSO.png)

</details>

Đếm số trong [1, n] (n ≤ 10^5) có đúng k ước.
**Hướng giải:** sàng số ước O(n log n). → [Lời giải](loi-giai/DEMSO/DEMSO.cpp)

### TICHDU – Tích lấy dư · HSG 2016, bài 1 · ★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề TICHDU](de-goc/TICHDU.png)

</details>

Tích các số trong [a, b] mod c (b ≤ 10^4, c ≤ 10^9).
**Hướng giải:** nhân lấy dư từng bước (tích hai số < 10^9 vừa `long long`). Lời giải: [Phần 1 – Bài 3](../phan-1-kien-thuc/03-re-nhanh-vong-lap-ham.md).

### PHUONGTRINH – Phương trình · HSG 2015, bài 1 · ★★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề PHUONGTRINH](de-goc/PHUONGTRINH.png)

</details>

Đếm nghiệm nguyên dương của ax + by = c (≤ 10^9).
**Hướng giải:** duyệt x tới c/a chỉ được subtask. Đầy đủ: g = gcd(a,b), c không chia hết g ⇒ 0. Chia cho g; x ≡ c·a⁻¹ (mod b) bằng **Euclid mở rộng**; x0 = nghiệm dương nhỏ nhất, nghiệm x = x0 + t·b, cần a·x < c ⇒ đếm t. → [Lời giải](loi-giai/PHUONGTRINH/PHUONGTRINH.cpp)

### TAOSO – Tạo số · HSG 2015, bài 3 · ★★

<details><summary>📄 Xem đề đầy đủ</summary>

![Đề TAOSO](de-goc/TAOSO.png)

</details>

Phân tích t ≤ 10^9 thành tích các số nguyên tố, ghép các thừa số (theo thứ tự tùy ý) để được số lớn nhất.
**Hướng giải:** phân tích TSNT O(√t), sắp xếp các xâu theo `a + b > b + a`, nối lại. → [Lời giải](loi-giai/TAOSO/TAOSO.cpp)
