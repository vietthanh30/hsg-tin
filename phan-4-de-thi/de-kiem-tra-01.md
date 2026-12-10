# HSG9 – Đề kiểm tra số 1

*Đề thi học sinh giỏi lớp 9 môn Tin học – TP Đà Nẵng, năm học 2022 – 2023*

**Thời gian làm bài: 150 phút** (đề gốc để trống) · [Bản PDF gốc](de-goc/de-kiem-tra-01.pdf) (có lời giải và code C++)

| Bài | Tên bài | File CT | File input | File output | Điểm |
|---|---|---|---|---|---|
| 1 | Ước thực sự | UTS.* | UTS.INP | UTS.OUT | 5 |
| 2 | Đếm ký tự | DKT.* | DKT.INP | DKT.OUT | 5 |
| 3 | Số nguyên tố đối xứng | NTDX.* | NTDX.INP | NTDX.OUT | 5 |
| 4 | Tổng các hoán vị | TONGHV.* | TONGHV.INP | TONGHV.OUT | 5 |

*Dấu \* được thay thế bởi PAS, CPP hoặc PY tương ứng với ngôn ngữ lập trình sử dụng. Đề gốc không ghi điểm từng bài – chia đều 5 điểm/bài (thang 20).*

---

## Bài 1. UTS – Ước thực sự lớn nhất

Số tự nhiên y được gọi là một *ước thực sự* của số tự nhiên x nếu x chia hết cho y và x > y.

**Yêu cầu:** Cho một số nguyên dương x (với x > 1), hãy tìm số y là ước thực sự lớn nhất của số x.

**Input (UTS.INP):** Một số nguyên dương x.

**Output (UTS.OUT):** Ghi ra số nguyên y thỏa mãn yêu cầu của đề bài.

**Giới hạn:**
- Có 70% test tương ứng với x ≤ 10⁶.
- Có 20% test tương ứng với x ≤ 10⁸.
- Có 10% test tương ứng với x ≤ 10¹⁰.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 10 | 5 | Các ước thực sự của 10 là 1, 2, 5. |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- Nếu p là ước nhỏ nhất lớn hơn 1 của x thì ước thực sự lớn nhất của x là x / p.
- Duyệt i từ 2 đến √x; gặp i đầu tiên mà x chia hết cho i thì in ra x / i. Không có i nào thì x là số nguyên tố, đáp án 1.
- Độ phức tạp O(√x): với x ≤ 10¹⁰ chỉ cần tối đa 10⁵ phép thử. **Bẫy:** x tới 10¹⁰ – dùng `long long`, điều kiện `i * i <= x` với `i` kiểu `long long`.
- Kỹ thuật: [Chương VII – số học](../phan-2-thuat-toan/cpp/07-so-hoc.md).

→ [Lời giải C++](loi-giai/UTS/UTS.cpp) · [Lời giải Python](loi-giai/UTS/UTS.py)

</details>

---

## Bài 2. DKT – Đếm ký tự

Cho một xâu ký tự s.

**Yêu cầu:** Hãy đếm số lượng ký tự xuất hiện ít nhất 2 lần trong xâu ký tự s (có phân biệt chữ hoa và chữ thường).

**Input (DKT.INP):** Xâu s có không quá 255 ký tự.

**Output (DKT.OUT):** Số lượng ký tự xuất hiện ít nhất 2 lần.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| abcbMbdmccccd | 3 | Các ký tự b, c, d xuất hiện ít nhất 2 lần. |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- Mảng đếm: `d[c]` = số lần ký tự c xuất hiện; đếm số c có `d[c] > 1`.
- **Bẫy:** xâu có thể chứa dấu cách – đọc bằng `getline` (Python: `input()`); `char` trong C++ có thể âm, ép `unsigned char` trước khi làm chỉ số; ký tự hoa và thường khác nhau (M và m).
- Kỹ thuật: [Chương IV – mảng đếm](../phan-2-thuat-toan/cpp/04-mang-dem-map.md).

→ [Lời giải C++](loi-giai/DKT/DKT.cpp) · [Lời giải Python](loi-giai/DKT/DKT.py)

</details>

---

## Bài 3. NTDX – Số nguyên tố đối xứng

Một số được gọi là *số nguyên tố đối xứng* nếu nó là một số nguyên tố và khi đọc số này từ trái sang phải hay từ phải sang trái đều như nhau. Chẳng hạn số 131 là số nguyên tố đối xứng.

**Yêu cầu:** Cho trước một số nguyên dương x. Hãy tính xem có bao nhiêu số nguyên tố đối xứng lớn hơn 10 và bé hơn x.

**Input (NTDX.INP):** Một số nguyên dương x.

**Output (NTDX.OUT):** Ghi số nguyên m thỏa mãn yêu cầu của đề bài.

**Giới hạn:**
- Có 50% test tương ứng với x ≤ 10⁴.
- Có 30% test tương ứng với x ≤ 10⁶.
- Có 20% test tương ứng với x ≤ 10¹⁰.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 150 | 3 | Có 3 số nguyên tố đối xứng lớn hơn 10 và bé hơn 150 là 11, 101 và 131. |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- **Subtask x ≤ 10⁶:** duyệt mọi số, kiểm tra đối xứng rồi kiểm tra nguyên tố (hoặc sàng).
- **Đủ điểm:** không duyệt mọi số mà *sinh trực tiếp* số đối xứng từ nửa đầu i < 10⁵: số lẻ chữ số (i = 13 → 131) và chẵn chữ số (i = 13 → 1331); số nào > 10, < x và nguyên tố thì đếm. Kiểm tra nguyên tố thử ước dạng 6k ± 1 tới √a.
- **Nhận xét:** mọi số đối xứng có chẵn chữ số đều chia hết cho 11, nên nhóm này chỉ có 11 là nguyên tố.
- **Bẫy:** "lớn hơn 10 và **bé hơn** x" – không tính chính x; `j * j <= a` với `j` kiểu `long long`.
- Kỹ thuật: [Chương VII – số học](../phan-2-thuat-toan/cpp/07-so-hoc.md), số đối xứng ở [Chương III](../phan-2-thuat-toan/cpp/03-cong-thuc-toan-hoc.md) (bài XDX).

→ [Lời giải C++](loi-giai/NTDX/NTDX.cpp) · [Lời giải Python](loi-giai/NTDX/NTDX.py)

</details>

---

## Bài 4. TONGHV – Tổng của các hoán vị

Cho trước một số tự nhiên x có n chữ số và không có 2 chữ số nào giống nhau. Người ta thay đổi trật tự các chữ số của số x cho nhau để được số tự nhiên mới cũng có n chữ số, và mỗi số mới này được gọi là một *hoán vị* của số x.

**Yêu cầu:** Tính tổng của số x và tất cả các hoán vị của x.

**Input (TONGHV.INP):** Một số nguyên dương x.

**Output (TONGHV.OUT):** Ghi số nguyên m thỏa mãn yêu cầu của đề bài.

**Giới hạn:**
- Có 30% test tương ứng với x ≤ 10³.
- Có 20% test tương ứng với x ≤ 10⁵.
- Có 30% test tương ứng với x ≤ 10⁸.
- Có 20% test tương ứng với x ≤ 10¹⁰.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 123 | 1332 | Tổng của số 123 và các hoán vị của nó là: 123 + 132 + 213 + 231 + 312 + 321 = 1332. |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- Mỗi chữ số đứng ở mỗi hàng đúng (n − 1)! lần: S = T · (n − 1)! · (10ⁿ⁻¹ + … + 10 + 1), T là tổng các chữ số.
- **Bẫy:** x có chữ số 0 thì các hoán vị có 0 đứng đầu **không** tính (không còn n chữ số); tổng của chúng là S′ = T · (n − 2)! · (10ⁿ⁻² + … + 1), đáp số S − S′. Ví dụ 2910 → 77328 (không phải 79992).
- Kết quả ≤ 45 · 9! · 1111111111 ≈ 1,8·10¹⁶ – vừa `long long`.
- Cùng bài với [TONGHV ở Phần 2](../phan-2-thuat-toan/cpp/03-cong-thuc-toan-hoc.md) – dùng chung lời giải và bộ test [`phan-2-thuat-toan/loi-giai/TONGHV/`](../phan-2-thuat-toan/loi-giai/TONGHV/).

→ [Lời giải C++ (trong PDF gốc)](de-goc/de-kiem-tra-01.pdf) · [Lời giải C++ vét cạn hoán vị](../phan-2-thuat-toan/loi-giai/TONGHV/TONGHV.cpp) · [Lời giải Python](../phan-2-thuat-toan/loi-giai/TONGHV/TONGHV.py)

</details>

— HẾT —
