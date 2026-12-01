# Bài 2. Kiểu dữ liệu, phép toán – Python không tràn số, nhưng có bẫy khác

Ở C++, tràn số là nguyên nhân mất điểm số 1. Python **không tràn số nguyên** (số `int` lớn tùy ý), nên thay vào đó học sinh hay mất điểm vì: **chia ra số thực**, **làm tròn sai với số âm**, **căn bậc hai bằng `float`**, và **chạy chậm** khi số quá lớn.

## 1. Bảng kiểu dữ liệu

| Kiểu | Phạm vi | Khi nào dùng |
|---|---|---|
| `int` | **không giới hạn** | mọi số nguyên. Số càng nhiều chữ số càng chậm (nhân hai số 10^5 chữ số mất cỡ giây) |
| `float` | ~15–16 chữ số chính xác (như `double` của C++) | số thực; **không** dùng cho số nguyên > 2^53 ≈ 9·10^15 |
| `fractions.Fraction` | phân số chính xác | so sánh/cộng phân số (bài HONSO, DRB) khi số lượng ít |
| `decimal.Decimal` | số thập phân, độ chính xác tùy chỉnh | khi đề đòi in nhiều chữ số thập phân chính xác |
| `bool` | `True`/`False` (cũng là số 1/0) | `sum(x > 0 for x in a)` đếm số phần tử dương |

> **Quy tắc vàng:** chỉ dùng phép toán số nguyên (`//`, `%`, `*`, `math.isqrt`) cho bài số nguyên. Hễ xuất hiện `/`, `math.sqrt`, `**0.5` với số lớn là phải nghi ngờ.

## 2. Bẫy "chia ra số thực"

```python
a = 10**18 + 1
print(a / 1)              # 1e+18          <- toán tử / LUÔN trả về float, mất chữ số
print(int(a / 1))         # 1000000000000000000   SAI (mất +1)
print(a // 1)             # 1000000000000000001   ĐÚNG
print(10**17 * 3 // 7)    # dùng // cho chia nguyên

# so sánh float với số nguyên lớn cũng sai:
print(float(10**16) == float(10**16 + 1))   # True (!)
```

**Kiểm tra nhanh trước khi nộp:** tìm mọi dấu `/` trong bài. Nếu kết quả cần là số nguyên → đổi thành `//`.

## 3. Chia nguyên, chia lấy dư, làm tròn – KHÁC C++ với số âm

```python
a, b = 17, 5
print(a // b, a % b)          # 3 2
print(-17 // 5, -17 % 5)      # -4 3   (Python làm tròn XUỐNG; C++ cho -3 -2)

# Chia làm tròn lên (a, b > 0):
print((a + b - 1) // b)       # 4
print(-(-a // b))             # 4   (cách viết gọn, đúng cả khi a âm)

# Số dư với mod dương LUÔN không âm trong Python:
print(-17 % 5)                # 3   (C++ phải viết ((v % m) + m) % m)

# Muốn "làm tròn về 0" như C++ (hiếm khi cần):
def cdiv_trunc(a, b):
    q = abs(a) // abs(b)
    return q if (a >= 0) == (b > 0) else -q
print(cdiv_trunc(-17, 5))     # -3

# round() làm tròn "về số chẵn" khi đúng nửa (banker's rounding):
print(round(2.5), round(3.5))         # 2 4  (không phải 3 4!)
print(int(2.5 + 0.5))                 # 3    (làm tròn kiểu thông thường cho số dương)
```

> Khi dịch lời giải C++ sang Python: chỗ nào C++ chia/dư với **số có thể âm**, kết quả hai ngôn ngữ **khác nhau**. Đọc kỹ đề xem cần làm tròn kiểu nào.

## 4. Căn bậc hai chính xác cho số lớn

`math.sqrt` trả về `float`, với số ~10^18 có thể lệch ±1. Dùng `math.isqrt` (Python ≥ 3.8): **căn nguyên chính xác** với số bao nhiêu chữ số cũng được.

```python
import math
x = 999999999999999999
print(math.isqrt(x))                 # 999999999
print(int(math.sqrt(x)))             # 1000000000  SAI (float làm tròn lên)

def is_square(n):                    # kiểm tra số chính phương
    r = math.isqrt(n)
    return r * r == n
print(is_square(10**18), is_square(10**18 + 1))   # True False

def icbrt(n):                        # căn bậc 3 nguyên (n >= 0): ước lượng rồi hiệu chỉnh
    r = round(n ** (1 / 3))
    while r ** 3 > n: r -= 1
    while (r + 1) ** 3 <= n: r += 1
    return r
print(icbrt(10**18 - 1))             # 999999
```

## 5. So sánh số thực

Không so sánh `==` với số thực. Dùng sai số: `abs(a - b) < 1e-9`. Tốt nhất: **biến đổi về số nguyên** (nhân chéo) — trong Python còn không sợ tràn khi nhân chéo:

```python
from fractions import Fraction
a, b, c, d = 1, 3, 2, 6
if a * d == c * b:                       # so sánh a/b và c/d (b, d > 0)
    print("bang nhau")
print(Fraction(a, b) == Fraction(c, d))  # True — Fraction tự rút gọn, so sánh chính xác
print(0.1 + 0.2 == 0.3)                  # False (!)
```

> `Fraction` tiện nhưng **chậm** (mỗi phép tính đều gọi gcd). Dùng cho vài nghìn phép; với 10^5–10^6 phép thì tự nhân chéo.

## 6. Thao tác bit cơ bản

| Biểu thức | Ý nghĩa |
|---|---|
| `x & 1` | x lẻ? |
| `x >> 1`, `x << 1` | chia 2 (làm tròn xuống), nhân 2 |
| `1 << k` | 2^k (không cần `1LL` như C++) |
| `mask >> i & 1` | bit thứ i của mask (dùng để duyệt tập con — bài TIMSO6) |
| `bin(x).count("1")` | số bit 1 (Python ≥ 3.10 có `x.bit_count()`) |
| `x.bit_length()` | số bit cần để biểu diễn x (`= floor(log2 x) + 1`) |

## 7. Tốc độ: cái giá của "không tràn số"

Python chạy chậm hơn C++ khoảng **30–50 lần** với vòng lặp thuần. Số càng lớn càng chậm:

```python
# Tính a*b mod m: KHÔNG để tích phình to rồi mới lấy dư
m = 10**9 + 7
r = 1
for i in range(1, 100001):
    r = r * i % m          # ĐÚNG: r luôn < m
print(r)
# r = r * i  (lấy dư ở cuối) -> r có ~450.000 chữ số, chậm hơn hàng trăm lần
print(pow(3, 10**18, m))   # lũy thừa nhanh có sẵn: pow(a, n, m)
```

---

## Bài tập

**2.1. (kiểu HOAHOC)** Cho A, B ≤ 10^18. In `A/3 + B/2` (phần nguyên). Hỏi: viết `A/3 + B/2` rồi `int(...)` có đúng không?

**2.2. (kiểu EGGS)** Cho n ≤ 10^9 khay trứng, mỗi khay 12 quả. In số quả.

**2.3.** Cho a, b ≤ 10^9. In `a·b mod 10^9+7`.

**2.4.** Cho a, b, c (|·| ≤ 10^9). In phần nguyên của `(a + b + c) / 3` theo kiểu làm tròn xuống (kể cả khi âm).

**2.5. (kiểu DRB)** Hai robot ở vị trí S1, S2 chạy cùng chiều với vận tốc V1, V2. In phần nguyên thời gian gặp nhau, hoặc -1.

<details><summary>Lời giải 2.1</summary>

**Không đúng:** `A/3` là `float`, chỉ giữ khoảng 15–16 chữ số, nên với A ~ 10^18 kết quả bị sai ở các chữ số cuối. Phải dùng `//`.

```python
A, B = map(int, input().split())
print(A // 3 + B // 2)        # KHÔNG viết int(A/3 + B/2): / ra float, mất chữ số khi A ~ 10^18
```

</details>

<details><summary>Lời giải 2.2</summary>

Python không tràn số, chỉ cần nhân.

```python
n = int(input())
print(n * 12)                 # Python không tràn số; C++ phải dùng long long
```

</details>

<details><summary>Lời giải 2.3</summary>

Python tính đúng tích lớn, chỉ cần `% MOD`. Với số rất lớn có thể dùng `pow(a, b, MOD)` cho lũy thừa.

```python
MOD = 10**9 + 7
a, b = map(int, input().split())
print(a * b % MOD)            # a*b tới 10^18: Python tính đúng, không cần lấy dư trước
```

</details>

<details><summary>Lời giải 2.4</summary>

`//` của Python đã làm tròn **xuống**, kể cả với số âm (−7 // 3 = −3), nên không cần xử lý gì thêm.

```python
import sys
a, b, c = map(int, sys.stdin.read().split())
print((a + b + c) // 3)       # // của Python đã làm tròn xuống, kể cả số âm: -7 // 3 = -3
```

</details>

<details><summary>Lời giải 2.5</summary>

Robot ở phía sau đuổi kịp chỉ khi chạy nhanh hơn; thời gian = khoảng cách / hiệu vận tốc, cả hai đều dương nên phép chia nguyên chính là phần nguyên. Các trường hợp còn lại in −1. Input theo đề DRB: 4 dòng S1, V1, S2, V2.

```python
import sys
s1, v1, s2, v2 = map(int, sys.stdin.read().split())
# Robot đi sau chỉ đuổi kịp khi chạy nhanh hơn. Thời gian = khoảng cách / hiệu vận tốc.
if s1 < s2 and v1 > v2:
    print((s2 - s1) // (v1 - v2))
elif s2 < s1 and v2 > v1:
    print((s1 - s2) // (v2 - v1))
else:
    print(-1)
```

</details>
