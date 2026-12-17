# Tin nâng cao lớp 6 – Bài tập cơ bản (nhập xuất, phép toán, rẽ nhánh, vòng lặp)

> Các bộ bài lớp 6: **Cơ bản** NM001–NM004 (trang này) · **Xâu kí tự** STR001–STR006: [`README.md`](README.md) · **Hàm** CB001–CB010: [`bai-tap-ham.md`](bai-tap-ham.md).

Bốn bài khởi động cho học sinh mới học. Lời giải C++ và Python ở [`loi-giai/`](loi-giai/), mỗi bài 10 test sinh bằng [`loi-giai/sinh_test_co_ban.py`](loi-giai/sinh_test_co_ban.py) (đáp án tính độc lập, đối chiếu với cả hai lời giải).

Trên HSG Judge: bài `nm001` … `nm004`, nhóm **Tin nâng cao lớp 6**, dạng **Cơ bản**, do giáo viên `gv_nvt` tạo. Mọi bài đọc từ bàn phím, ghi ra màn hình, giới hạn 1 giây (Python 3 giây), 256 MB.

| Bài | Mã | Tên bài | Kiến thức |
|---|---|---|---|
| 1 | NM001 | Tổng hai số | Nhập hai số trên một dòng |
| 2 | NM002 | Tổng từ 1 đến n | Vòng lặp, biến tích luỹ |
| 3 | NM003 | Số lớn hơn | Rẽ nhánh if/else |
| 4 | NM004 | Tiền thừa | Phép toán, bài toán thực tế |

---

## Bài 1. NM001 – Tổng hai số

Nhập vào hai số nguyên a và b. In ra tổng a + b.

**Input:** Một dòng hai số nguyên a, b cách nhau một dấu cách (−10⁹ ≤ a, b ≤ 10⁹).

**Output:** Tổng a + b.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 3 5 | 8 | 3 + 5 = 8 |
| -7 4 | -3 | −7 + 4 = −3 |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- Hai số trên **cùng một dòng**: Python đọc bằng `a, b = map(int, input().split())`; viết `int(input())` sẽ báo lỗi.
- **Bẫy (C++):** tổng có thể tới 2·10⁹, vượt `int` – dùng `long long`.

→ [Lời giải C++](loi-giai/NM001/NM001.cpp) · [Lời giải Python](loi-giai/NM001/NM001.py)

</details>

---

## Bài 2. NM002 – Tổng từ 1 đến n

Nhập vào số tự nhiên n. Tính tổng các số tự nhiên liên tiếp từ 1 đến n: S = 1 + 2 + … + n.

**Input:** Một số nguyên n (1 ≤ n ≤ 10⁶).

**Output:** Tổng S.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 10 | 55 | 1 + 2 + … + 10 = 55 |
| 1 | 1 | Chỉ có số 1 |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- Biến `tong = 0` trước vòng lặp, cho i chạy từ 1 đến n (`range(1, n + 1)`), cộng dồn `tong += i`, in sau vòng lặp.
- Cách khác: công thức S = n × (n + 1) / 2 (Python viết `n * (n + 1) // 2`).
- **Bẫy (C++):** với n = 10⁶ tổng khoảng 5·10¹¹ – biến tổng dùng `long long`.

→ [Lời giải C++](loi-giai/NM002/NM002.cpp) · [Lời giải Python](loi-giai/NM002/NM002.py)

</details>

---

## Bài 3. NM003 – Số lớn hơn

Nhập vào hai số nguyên a và b. In ra số lớn hơn trong hai số (nếu hai số bằng nhau thì in ra số đó).

**Input:** Một dòng hai số nguyên a, b cách nhau một dấu cách (−10⁹ ≤ a, b ≤ 10⁹).

**Output:** Số lớn hơn trong hai số a, b.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 3 8 | 8 | 8 > 3 |
| 5 5 | 5 | Hai số bằng nhau |
| -4 -9 | -4 | −4 > −9 |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- `if a > b:` in a, `else:` in b. Khi a = b nhánh `else` in b, cũng đúng.
- Python có sẵn `max(a, b)`, nhưng nên tự viết bằng `if` để luyện rẽ nhánh.

→ [Lời giải C++](loi-giai/NM003/NM003.cpp) · [Lời giải Python](loi-giai/NM003/NM003.py)

</details>

---

## Bài 4. NM004 – Tiền thừa

Mẹ cho An x đồng để mua y cái bút, mỗi cái bút giá p đồng. Hỏi sau khi mua đủ y cái bút, An còn thừa bao nhiêu tiền?

**Input:** Một dòng ba số nguyên x, y, p cách nhau một dấu cách (1 ≤ y ≤ 1000, 1 ≤ p ≤ 10⁶, y × p ≤ x ≤ 10⁹ – tiền mẹ cho luôn đủ để mua).

**Output:** Số tiền thừa (đồng).

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 50000 3 7000 | 29000 | 3 bút hết 3 × 7000 = 21000 đồng, thừa 50000 − 21000 = 29000 |
| 20000 4 5000 | 0 | 4 bút hết đúng 20000 đồng |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- Tiền mua bút = y × p, tiền thừa = x − y × p. Nhân làm trước trừ, không cần ngoặc.
- Ba số trên một dòng: `x, y, p = map(int, input().split())`.

→ [Lời giải C++](loi-giai/NM004/NM004.cpp) · [Lời giải Python](loi-giai/NM004/NM004.py)

</details>
