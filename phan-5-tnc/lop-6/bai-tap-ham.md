# Tin nâng cao lớp 6 – Bài tập hàm (UCLN, BCNN, số nguyên tố)

Đề gốc: [`Python_bai_tap_ham.txt`](Python_bai_tap_ham.txt) (10 bài, yêu cầu viết hàm và chạy thử). Để chấm tự động, mỗi bài bổ sung khuôn dạng dữ liệu vào/ra, giới hạn và ví dụ; **chương trình vẫn phải viết đúng hàm đề yêu cầu** rồi gọi hàm đó trong phần chính. Các bài có nhiều lần chạy thử (Bài 1–5, 10) đọc T bộ dữ liệu – mỗi bộ là một lần gọi hàm. Hàm trả về `True`/`False` thì in `YES`/`NO`.

Lời giải C++ và Python ở [`loi-giai/`](loi-giai/), mỗi bài 10 test sinh bằng [`loi-giai/sinh_test_ham.py`](loi-giai/sinh_test_ham.py). 

Trên HSG Judge: bài `cb001` … `cb010`, nhóm **Tin nâng cao lớp 6**, dạng **Số học**, do giáo viên `gv_nvt` tạo. Mọi bài đọc từ bàn phím, ghi ra màn hình, giới hạn 1 giây, 256 MB.

| Bài | Mã | Tên bài | Hàm cần viết |
|---|---|---|---|
| 1 | CB001 | UCLN | `ucln(a, b)` |
| 2 | CB002 | BCNN | `bcnn(a, b)` |
| 3 | CB003 | Kiểm tra số nguyên tố | `la_nguyen_to(n)` |
| 4 | CB004 | Nguyên tố cùng nhau | `nguyen_to_cung_nhau(a, b)` |
| 5 | CB005 | Rút gọn phân số | `rut_gon(tu, mau)` |
| 6 | CB006 | Đếm số nguyên tố | `dem_nguyen_to(n)` |
| 7 | CB007 | UCLN của ba số | `ucln3(a, b, c)` |
| 8 | CB008 | Phân tích ra thừa số nguyên tố | `phan_tich(n)` |
| 9 | CB009 | Số nguyên tố sinh đôi | `in_sinh_doi(n)` |
| 10 | CB010 | Giả thuyết Goldbach | `goldbach(n)` |

---

## Bài 1. CB001 – UCLN

Viết hàm `ucln(a, b)` trả về ước chung lớn nhất của hai số nguyên dương a, b theo thuật toán Euclid.

**Input:** Dòng đầu là T (1 ≤ T ≤ 100). T dòng tiếp theo, mỗi dòng hai số nguyên a, b (1 ≤ a, b ≤ 10⁹).

**Output:** T dòng, dòng thứ i là `ucln(a, b)` của cặp thứ i.

**Ví dụ:**

| Input | Output |
|---|---|
| 2<br>48 18<br>17 5 | 6<br>1 |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- Euclid: `ucln(a, b) = ucln(b, a % b)`, dừng khi b = 0, lúc đó kết quả là a. Ví dụ 48, 18 → 18, 12 → 12, 6 → 6, 0 → **6**.
- **Bẫy:** thử từng số d từ min(a, b) giảm dần sẽ quá thời gian khi a, b cỡ 10⁹ và nguyên tố cùng nhau.

→ [Lời giải C++](loi-giai/CB001/CB001.cpp) · [Lời giải Python](loi-giai/CB001/CB001.py)

</details>

---

## Bài 2. CB002 – BCNN

Viết hàm `bcnn(a, b)` trả về bội chung nhỏ nhất của a và b, có gọi lại hàm `ucln` ở Bài 1.

**Input:** Dòng đầu là T (1 ≤ T ≤ 100). T dòng tiếp theo, mỗi dòng hai số nguyên a, b (1 ≤ a, b ≤ 10⁹).

**Output:** T dòng, dòng thứ i là `bcnn(a, b)` của cặp thứ i.

**Ví dụ:**

| Input | Output |
|---|---|
| 2<br>4 6<br>12 18 | 12<br>36 |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- `bcnn(a, b) = a / ucln(a, b) * b`.
- **Bẫy (C++):** BCNN có thể tới 10¹⁸ – dùng `long long`, và chia trước rồi mới nhân.

→ [Lời giải C++](loi-giai/CB002/CB002.cpp) · [Lời giải Python](loi-giai/CB002/CB002.py)

</details>

---

## Bài 3. CB003 – Kiểm tra số nguyên tố

Viết hàm `la_nguyen_to(n)` trả về `True` nếu n là số nguyên tố, ngược lại trả về `False`.

**Input:** Dòng đầu là T (1 ≤ T ≤ 50). T dòng tiếp theo, mỗi dòng một số nguyên n (1 ≤ n ≤ 10⁹).

**Output:** T dòng, in `YES` nếu n là số nguyên tố, `NO` nếu không.

**Ví dụ:**

| Input | Output |
|---|---|
| 5<br>1<br>2<br>17<br>21<br>97 | NO<br>YES<br>YES<br>NO<br>YES |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- n < 2 không phải số nguyên tố. Ngược lại thử chia n cho d = 2, 3, … chỉ **khi d × d ≤ n**: nếu n có ước lớn hơn √n thì nó cũng có ước nhỏ hơn √n.
- **Bẫy:** thử d tới n − 1 sẽ quá thời gian với n cỡ 10⁹.

→ [Lời giải C++](loi-giai/CB003/CB003.cpp) · [Lời giải Python](loi-giai/CB003/CB003.py)

</details>

---

## Bài 4. CB004 – Nguyên tố cùng nhau

Hai số gọi là nguyên tố cùng nhau nếu UCLN của chúng bằng 1. Viết hàm `nguyen_to_cung_nhau(a, b)`.

**Input:** Dòng đầu là T (1 ≤ T ≤ 100). T dòng tiếp theo, mỗi dòng hai số nguyên a, b (1 ≤ a, b ≤ 10⁹).

**Output:** T dòng, in `YES` nếu a, b nguyên tố cùng nhau, `NO` nếu không.

**Ví dụ:**

| Input | Output |
|---|---|
| 2<br>8 15<br>12 18 | YES<br>NO |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- Gọi lại `ucln` ở Bài 1: trả về `ucln(a, b) == 1`.

→ [Lời giải C++](loi-giai/CB004/CB004.cpp) · [Lời giải Python](loi-giai/CB004/CB004.py)

</details>

---

## Bài 5. CB005 – Rút gọn phân số

Viết hàm `rut_gon(tu, mau)` in ra tử số và mẫu số của phân số tối giản bằng phân số tu / mau.

**Input:** Dòng đầu là T (1 ≤ T ≤ 100). T dòng tiếp theo, mỗi dòng hai số nguyên tu, mau (1 ≤ tu, mau ≤ 10⁹).

**Output:** T dòng, mỗi dòng hai số nguyên x, y cách nhau một dấu cách – tử số và mẫu số của phân số tối giản x / y bằng tu / mau (mẫu số bằng 1 vẫn in ra 1).

**Ví dụ:**

| Input | Output |
|---|---|
| 3<br>12 18<br>45 60<br>6 3 | 2 3<br>3 4<br>2 1 |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- Chia cả tử và mẫu cho g = `ucln(tu, mau)`.
- Ví dụ 12 / 18: ucln(12, 18) = 6 nên phân số tối giản là 2 / 3, in ra `2 3`.

→ [Lời giải C++](loi-giai/CB005/CB005.cpp) · [Lời giải Python](loi-giai/CB005/CB005.py)

</details>

---

## Bài 6. CB006 – Đếm số nguyên tố

Viết hàm `dem_nguyen_to(n)` trả về số lượng các số nguyên tố không vượt quá n.

**Input:** Một số nguyên n (1 ≤ n ≤ 10⁴).

**Output:** Số lượng các số nguyên tố không vượt quá n.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 30 | 10 | 2, 3, 5, 7, 11, 13, 17, 19, 23, 29 |
| 1 | 0 | Không có số nguyên tố nào |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- Viết thêm hàm kiểm tra số nguyên tố (như Bài 3), rồi duyệt i từ 2 đến n, gặp số nguyên tố thì tăng biến đếm.

→ [Lời giải C++](loi-giai/CB006/CB006.cpp) · [Lời giải Python](loi-giai/CB006/CB006.py)

</details>

---

## Bài 7. CB007 – UCLN của ba số

Viết hàm `ucln3(a, b, c)` trả về UCLN của ba số nguyên dương, có gọi lại hàm `ucln`.

**Input:** Một dòng ba số nguyên a, b, c (1 ≤ a, b, c ≤ 10⁹).

**Output:** `ucln3(a, b, c)`.

**Ví dụ:**

| Input | Output |
|---|---|
| 24 36 60 | 12 |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- `ucln3(a, b, c) = ucln(ucln(a, b), c)`: ucln(24, 36) = 12, ucln(12, 60) = 12.

→ [Lời giải C++](loi-giai/CB007/CB007.cpp) · [Lời giải Python](loi-giai/CB007/CB007.py)

</details>

---

## Bài 8. CB008 – Phân tích ra thừa số nguyên tố

Viết hàm `phan_tich(n)` in ra n dưới dạng tích các thừa số nguyên tố.

**Input:** Một số nguyên n (2 ≤ n ≤ 10⁹).

**Output:** Một dòng dạng `n = p1^k1 * p2^k2 * ...` với p1 < p2 < … là các thừa số nguyên tố; số mũ bằng 1 thì không ghi `^1`. Các số, dấu `=` và `*` cách nhau đúng một dấu cách.

**Ví dụ:**

| Input | Output |
|---|---|
| 360 | 360 = 2^3 * 3^2 * 5 |
| 1001 | 1001 = 7 * 11 * 13 |
| 97 | 97 = 97 |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- Với d = 2, 3, … (khi d × d ≤ n): chừng nào n chia hết cho d thì chia n cho d và tăng số mũ.
- Hết vòng lặp mà n > 1 thì phần còn lại chính là một thừa số nguyên tố (ví dụ 97, hay 2 · 999983).
- **Bẫy:** cần lưu lại n ban đầu để in phần `n =`, vì n bị chia nhỏ dần.

→ [Lời giải C++](loi-giai/CB008/CB008.cpp) · [Lời giải Python](loi-giai/CB008/CB008.py)

</details>

---

## Bài 9. CB009 – Số nguyên tố sinh đôi

Hai số nguyên tố hơn kém nhau 2 đơn vị gọi là cặp sinh đôi, ví dụ 11 và 13. Viết hàm `in_sinh_doi(n)` in ra mỗi cặp trên một dòng (số lớn không vượt quá n) và trả về số cặp tìm được.

**Input:** Một số nguyên n (1 ≤ n ≤ 10⁴).

**Output:** Mỗi cặp sinh đôi (p, p + 2) với p + 2 ≤ n in trên một dòng (hai số cách nhau một dấu cách), theo p tăng dần. Dòng cuối cùng là số cặp tìm được (giá trị hàm trả về).

**Ví dụ:**

| Input | Output |
|---|---|
| 50 | 3 5<br>5 7<br>11 13<br>17 19<br>29 31<br>41 43<br>6 |
| 4 | 0 |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- Duyệt p từ 2 đến n − 2, nếu `la_nguyen_to(p)` và `la_nguyen_to(p + 2)` thì in cặp và tăng biến đếm.
- Không có cặp nào thì chỉ in một dòng `0`.

→ [Lời giải C++](loi-giai/CB009/CB009.cpp) · [Lời giải Python](loi-giai/CB009/CB009.py)

</details>

---

## Bài 10. CB010 – Giả thuyết Goldbach

Mọi số chẵn lớn hơn 2 đều viết được thành tổng của hai số nguyên tố. Viết hàm `goldbach(n)` trả về số nguyên tố p nhỏ nhất sao cho n − p cũng là số nguyên tố.

**Input:** Dòng đầu là T (1 ≤ T ≤ 100). T dòng tiếp theo, mỗi dòng một số chẵn n (4 ≤ n ≤ 10⁶).

**Output:** T dòng, dòng thứ i là `goldbach(n)` của số thứ i.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 3<br>28<br>100<br>4 | 5<br>3<br>2 | 28 = 5 + 23<br>100 = 3 + 97<br>4 = 2 + 2 |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- Thử p = 2, 3, 4, …: gặp p đầu tiên mà `la_nguyen_to(p)` và `la_nguyen_to(n - p)` thì trả về ngay (`return` thoát khỏi vòng lặp).
- Trong giới hạn bài, p nhỏ nhất không vượt quá vài trăm nên vòng lặp dừng rất sớm.

→ [Lời giải C++](loi-giai/CB010/CB010.cpp) · [Lời giải Python](loi-giai/CB010/CB010.py)

</details>
