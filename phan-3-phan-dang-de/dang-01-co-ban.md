# Dạng 1. Bài cơ bản: công thức, điều kiện, mô phỏng (12 bài)

**Vị trí trong đề:** gần như luôn là **bài 1** (5 điểm), đôi khi bài 2–3. **Dấu hiệu:** dữ liệu là vài số nguyên tới 10^9 – 10^18, không có mảng hoặc chỉ một mảng duyệt một lần.
**Kỹ thuật:** công thức O(1), đếm phần bù, xét trường hợp, mô phỏng trực tiếp, cẩn thận tràn số (`long long`, `__int128`, lấy dư).
**Lý thuyết:** [Chương III](../phan-2-thuat-toan/cpp/03-cong-thuc-toan-hoc.md), [Chương II](../phan-2-thuat-toan/cpp/02-xu-ly-so-lon.md), [Chương VIII](../phan-2-thuat-toan/cpp/08-to-hop.md), [Phần 1 – Bài 2](../phan-1-kien-thuc/cpp/02-kieu-du-lieu-va-tran-so.md).

> **Bẫy chung:** tràn `int`; dùng `double` cho số nguyên lớn; quên trường hợp "không tồn tại" (−1); nhân hai số 10^18 phải dùng `__int128` hoặc lấy dư từng bước.

Số bài `1.x` trùng với số thứ tự trong *Tập 2 – Đề thi HSG Tin Hà Nội theo dạng*; trong mỗi nhóm, bài xếp từ dễ đến khó.

| Nhóm | Bài |
|---|---|
| **1a.** Công thức – đếm – xét trường hợp | TG2 (1.2), CATHINH (1.3), HOAHOC (1.4), EVENPAIR (1.7), DRB (1.8), TBG (1.9), HONSO (1.12), PUZZLE (1.13) |
| **1b.** Lấy dư – tràn số | TICHDU (1.6), MAXPRO1 (1.10) |
| **1c.** Duyệt mảng đơn giản (đếm, max tiền tố) | DIEMTHUONG (1.5), VOTE (1.11) |

---

## 1a. Công thức – đếm – xét trường hợp

### 1.2. TG2 – Thời gian · HSG 2023, bài 1 · ★

![Đề TG2](de-goc/TG2.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Thi bắt đầu 8:00, thí sinh i làm T_i phút; in giờ kết thúc dạng `hh:mm`.
**Hướng giải:** tổng phút = 480 + T_i, `printf("%02d:%02d")`. → [Lời giải](loi-giai/TG2/TG2.cpp)

</details>

### 1.3. CATHINH – Cắt hình · HSG 2025, bài 1 · ★

![Đề CATHINH](de-goc/CATHINH.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Tờ giấy M×N, cắt hình vuông K×K nhiều nhất, hỏi diện tích thừa nhỏ nhất (≤ 10^9).
**Hướng giải:** số hình cắt được = (M/K)·(N/K) ⇒ thừa = M·N − (M/K)(N/K)·K². Mọi biến `long long`. → [Lời giải](loi-giai/CATHINH/CATHINH.cpp)

</details>

### 1.4. HOAHOC – Hóa học · HSG 2024, bài 1 · ★

![Đề HOAHOC](de-goc/HOAHOC.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

3Fe + 2O₂ → Fe₃O₄, biết số mol A, B ≤ 10^18, in phần nguyên số mol sản phẩm.
**Hướng giải:** chất nào hết trước quyết định: min(A/3, B/2). → [Lời giải](loi-giai/HOAHOC/HOAHOC.cpp)

</details>

### 1.7. EVENPAIR – Cặp số chẵn · THT 2022 vòng CK, bài 1 · ★

![Đề EVENPAIR](de-goc/EVENPAIR.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Đếm cặp 1 ≤ A ≤ B ≤ N (N ≤ 10^9) có A·B chẵn.
**Hướng giải:** phần bù: N(N+1)/2 − o(o+1)/2, o = ⌈N/2⌉ số lẻ. → [Lời giải](loi-giai/EVENPAIR/EVENPAIR.cpp)

</details>

### 1.8. DRB – Đua robot · HSG 2022, bài 1 · ★

![Đề DRB](de-goc/DRB.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Hai robot chuyển động cùng chiều từ S1, S2 với vận tốc V1, V2; phần nguyên thời gian gặp nhau hoặc −1.
**Hướng giải:** robot phía sau phải nhanh hơn: nếu S1 < S2 và V1 > V2 thì t = (S2 − S1)/(V1 − V2) (chia nguyên); đối xứng nếu S2 < S1; còn lại −1. Không dùng số thực. (Lời giải mẫu trong [Phần 1 – Bài 2](../phan-1-kien-thuc/cpp/02-kieu-du-lieu-va-tran-so.md).)

</details>

### 1.9. TBG – Tải bài giảng · HSG 2022, bài 3 · ★

![Đề TBG](de-goc/TBG.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Video Z giây, cần X MB/giây, mạng tải Y MB/giây (Y < X). Chờ T0 giây ít nhất để xem liên tục.
**Hướng giải:** điều kiện tại giây t: (T0 + t)·Y ≥ t·X, chặt nhất ở t = Z ⇒ T0 = ⌈Z(X − Y)/Y⌉. Subtask 80% (≤ 100) có thể thử T0 tăng dần và mô phỏng.

</details>

### 1.12. HONSO – Hỗn số · THT 2022 vòng SK, bài 1 · ★★

![Đề HONSO](de-goc/HONSO.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Từ 3 số nguyên tạo hỗn số a b/c (c ≠ 0) lớn nhất.
**Hướng giải:** thử 6 hoán vị, giá trị (a·c + b)/c, so sánh bằng nhân chéo (đưa mẫu về dương, dùng `__int128`). Lời giải mẫu: [Phần 1 – Bài 6](../phan-1-kien-thuc/cpp/06-thu-vien-stl.md).

</details>

### 1.13. PUZZLE – Ghép hình · THT 2021 vòng CK, bài 1 · ★★

![Đề PUZZLE](de-goc/PUZZLE.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Ghép 3 hình chữ nhật thành hình chữ nhật lớn (không chồng), in ⌊đường chéo⌋ lớn nhất hoặc −1.
**Hướng giải:** vét: 3! thứ tự × 2³ cách xoay × 2 kiểu ghép: (1) cả 3 xếp thành hàng cùng chiều cao; (2) hai hình xếp chồng cùng chiều rộng, đặt cạnh hình thứ ba có chiều cao bằng tổng. Cạnh tới 2·10^9 ⇒ cạnh lớn tới 6·10^9, bình phương tới 7,2·10^19 > `long long` ⇒ `__int128`/`unsigned long long` + căn nguyên hiệu chỉnh.

</details>

## 1b. Lấy dư – tràn số

### 1.6. TICHDU – Tích lấy dư · HSG 2016, bài 1 · ★

![Đề TICHDU](de-goc/TICHDU.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Tích các số trong [a, b] mod c (b ≤ 10^4, c ≤ 10^9).
**Hướng giải:** nhân lấy dư từng bước (tích hai số < 10^9 vừa `long long`). Lời giải: [Phần 1 – Bài 3](../phan-1-kien-thuc/cpp/03-re-nhanh-vong-lap-ham.md).

</details>

### 1.10. MAXPRO1 – Tích lớn nhất · HSG 2021, bài 1 · ★★

![Đề MAXPRO1](de-goc/MAXPRO1.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

Tích lớn nhất của 2 trong 3 số (|·| ≤ 10^18), in phần dư cho M (≤ 10^18).
**Hướng giải:** tích tới 10^36 ⇒ `__int128` để so sánh và lấy dư; số âm phải đưa phần dư về [0, M). Subtask 70% (≤ 10^9): `long long` đủ cho tích nhưng vẫn phải xử lý dư âm. → [Lời giải](loi-giai/MAXPRO1/MAXPRO1.cpp)

</details>

## 1c. Duyệt mảng đơn giản (đếm, max tiền tố)

### 1.5. DIEMTHUONG – Điểm thưởng · HSG 2016, bài 2 · ★

![Đề DIEMTHUONG](de-goc/DIEMTHUONG.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

In max(a1..ak) với mọi k. **Hướng giải:** max tiền tố O(n).

</details>

### 1.11. VOTE – Bỏ phiếu · HSG 2021, bài 2 · ★

![Đề VOTE](de-goc/VOTE.png)

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

N ≤ 5000 phiếu, mỗi phiếu N ô 'X'/'0'. In số người nhiều phiếu nhất, số phiếu, danh sách.
**Hướng giải:** `cnt[j]` += (ô j là 'X'). Dữ liệu 25 triệu ký tự ⇒ đọc nhanh (`cin` đã tắt đồng bộ, đọc từng token `char`). Ô "không hợp lệ" (khác 'X') coi như 0.

</details>
