# Tin nâng cao lớp 6 – Bài tập xâu kí tự

> Các bộ bài lớp 6: **Cơ bản** NM001–NM004: [`bai-tap-co-ban.md`](bai-tap-co-ban.md) · **Xâu kí tự** STR001–STR006 (trang này) · **Hàm** CB001–CB010 – UCLN, BCNN, số nguyên tố: [`bai-tap-ham.md`](bai-tap-ham.md).

Đề gốc: [`Python_bai_tap_string.txt`](Python_bai_tap_string.txt) (6 bài, chỉ có yêu cầu). Phần dưới bổ sung khuôn dạng dữ liệu, giới hạn và ví dụ để chấm tự động. Lời giải C++ và Python ở [`loi-giai/`](loi-giai/), mỗi bài 10 test sinh bằng [`loi-giai/sinh_test.py`](loi-giai/sinh_test.py).

Trên HSG Judge: bài `str001` … `str006`, nhóm **Tin nâng cao lớp 6**, dạng **Xâu**, do giáo viên `gv_nvt` tạo. Mọi bài đọc từ bàn phím, ghi ra màn hình, giới hạn 1 giây, 256 MB.

| Bài | Mã | Tên bài | Kiến thức |
|---|---|---|---|
| 1 | STR001 | Kí tự cuối cùng | Chỉ số trong xâu |
| 2 | STR002 | In 10 lần | Vòng lặp, nhân xâu |
| 3 | STR003 | Chữ cái thứ 5 và thứ 9 | Chỉ số, chữ hoa |
| 4 | STR004 | Đếm chữ số | Duyệt xâu, đếm |
| 5 | STR005 | Xâu đảo ngược | Duyệt ngược |
| 6 | STR006 | Xâu đối xứng | So sánh hai đầu |

---

## Bài 1. STR001 – Kí tự cuối cùng

Nhập vào một xâu kí tự. In ra kí tự cuối cùng của xâu.

**Input:** Một dòng chứa xâu s (độ dài từ 1 đến 1000, có thể có dấu cách nhưng không có dấu cách ở đầu và cuối xâu).

**Output:** Kí tự cuối cùng của xâu s.

**Ví dụ:**

| Input | Output |
|---|---|
| Hello World | d |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- Xâu có n kí tự thì các chỉ số là 0, 1, …, n − 1; kí tự cuối là `s[n - 1]`. Python viết gọn `s[-1]`.
- **Bẫy:** xâu có dấu cách – C++ đọc bằng `getline(cin, s)`, không dùng `cin >> s`.

→ [Lời giải C++](loi-giai/STR001/STR001.cpp) · [Lời giải Python](loi-giai/STR001/STR001.py)

</details>

---

## Bài 2. STR002 – In 10 lần

Nhập vào một chữ cái. In ra 10 lần liên tiếp chữ cái đó.

**Input:** Một chữ cái tiếng Anh c (chữ thường hoặc chữ hoa).

**Output:** Một dòng gồm 10 chữ c viết liền nhau.

**Ví dụ:**

| Input | Output |
|---|---|
| a | aaaaaaaaaa |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- Vòng lặp 10 lần, mỗi lần in c (không xuống dòng). Python: `c * 10` là xâu c lặp lại 10 lần.

→ [Lời giải C++](loi-giai/STR002/STR002.cpp) · [Lời giải Python](loi-giai/STR002/STR002.py)

</details>

---

## Bài 3. STR003 – Chữ cái thứ 5 và thứ 9

Nhập vào một xâu gồm các chữ cái thường không dấu. In ra chữ cái thứ 5 và thứ 9 dưới dạng in hoa trên cùng một dòng, hai chữ cái cách nhau bởi một dấu cách.

**Input:** Một dòng chứa xâu s gồm chữ cái thường a–z, độ dài từ 9 đến 1000.

**Output:** Chữ cái thứ 5 và thứ 9 của s viết hoa, cách nhau một dấu cách.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| tinhocvanguoi | O N | Chữ thứ 5 là o, chữ thứ 9 là n |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- Chỉ số bắt đầu từ 0 nên chữ thứ 5 là `s[4]`, chữ thứ 9 là `s[8]`.
- Đổi sang chữ hoa: C++ `toupper(c)`, Python `c.upper()`.

→ [Lời giải C++](loi-giai/STR003/STR003.cpp) · [Lời giải Python](loi-giai/STR003/STR003.py)

</details>

---

## Bài 4. STR004 – Đếm chữ số

Nhập vào một xâu kí tự. Đếm và cho biết trong xâu có bao nhiêu kí tự số.

**Input:** Một dòng chứa xâu s (độ dài từ 1 đến 1000, có thể có dấu cách nhưng không có dấu cách ở đầu và cuối xâu).

**Output:** Số kí tự là chữ số (`0` đến `9`) trong s.

**Ví dụ:**

| Input | Output |
|---|---|
| a1b2c3 d4e5 | 5 |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- Duyệt từng kí tự c, tăng biến đếm khi `'0' <= c <= '9'`.
- **Bẫy:** xâu có dấu cách – C++ dùng `getline`.

→ [Lời giải C++](loi-giai/STR004/STR004.cpp) · [Lời giải Python](loi-giai/STR004/STR004.py)

</details>

---

## Bài 5. STR005 – Xâu đảo ngược

Nhập vào một xâu kí tự. In ra xâu đảo ngược của xâu vừa nhập.

**Input:** Một dòng chứa xâu s (độ dài từ 1 đến 1000, có thể có dấu cách nhưng không có dấu cách ở đầu và cuối xâu).

**Output:** Xâu s viết theo thứ tự ngược lại.

**Ví dụ:**

| Input | Output |
|---|---|
| Hello World | dlroW olleH |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- Duyệt i từ n − 1 về 0, ghép `s[i]` vào xâu kết quả. Python: `s[::-1]`.

→ [Lời giải C++](loi-giai/STR005/STR005.cpp) · [Lời giải Python](loi-giai/STR005/STR005.py)

</details>

---

## Bài 6. STR006 – Xâu đối xứng

Nhập vào một xâu kí tự. Kiểm tra xem xâu có phải là xâu đối xứng không (đọc từ trái sang phải và từ phải sang trái đều giống nhau). In ra 1 nếu là xâu đối xứng, in ra 0 nếu không phải.

**Input:** Một dòng chứa xâu s (độ dài từ 1 đến 1000, có thể có dấu cách nhưng không có dấu cách ở đầu và cuối xâu). Chữ hoa và chữ thường là khác nhau.

**Output:** 1 nếu s đối xứng, 0 nếu không.

**Ví dụ:**

| Input | Output |
|---|---|
| racecar | 1 |
| Aba | 0 |

<details><summary>💡 Hướng giải (bấm để xem — tự làm trước!)</summary>

- So sánh `s[i]` với `s[n - 1 - i]` với i từ 0 đến n/2 − 1; có một cặp khác nhau thì không đối xứng.
- Python: xâu đối xứng khi `s == s[::-1]`.
- **Bẫy:** `A` và `a` khác nhau, nên `Aba` không đối xứng.

→ [Lời giải C++](loi-giai/STR006/STR006.cpp) · [Lời giải Python](loi-giai/STR006/STR006.py)

</details>
