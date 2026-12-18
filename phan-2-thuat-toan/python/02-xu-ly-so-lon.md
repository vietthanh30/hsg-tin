# II. CÁC THUẬT TOÁN XỬ LÝ SỐ LỚN

> 🐍 **Bản Python** — đề bài, ví dụ và ý tưởng giải giữ nguyên theo Cẩm nang; code được viết lại bằng Python và đã chạy thử với ví dụ của đề. Code C++/Pascal gốc: [bản C++](../cpp/02-xu-ly-so-lon.md).

> **Python và số lớn:** kiểu `int` của Python **tự xử lý số lớn tùy ý** — cộng, nhân, so sánh số 1000 chữ số chỉ cần `a + b`, `a * b`, `a < b`. Chương này vẫn giữ các hàm "mô phỏng phép tính bằng xâu" để hiểu cách làm (và vì đề thi có thể yêu cầu xử lý từng chữ số), nhưng khi đi thi hãy dùng `int` trực tiếp.
>
> ⚠️ **Bẫy Python ≥ 3.11:** `int(s)` và `str(x)` **báo lỗi** khi số có quá 4300 chữ số (`ValueError: Exceeds the limit (4300 digits)`). Gặp số lớn hơn: thêm `sys.set_int_max_str_digits(0)` ở đầu chương trình (chỉ có từ 3.11; bản cũ hơn không có giới hạn này nên bọc trong `if hasattr(sys, "set_int_max_str_digits")`). Đổi xâu ↔ số với 10⁶ chữ số vẫn **rất chậm** (bậc hai) → lúc đó phải làm trên xâu/list chữ số như các hàm bên dưới.

> Bản gốc: [thuat_toan_NQV.pdf – trang 6](../thuat_toan_NQV.pdf#page=9)

## 1. So sánh 2 số lớn

> **Công dụng**: giúp so sánh 2 số nguyên lớn đến 10⁶ chữ số.

### Bài 6. SO – So sánh

Cho 2 số nguyên dương **A, B (0 < A, B ≤ 10¹⁰⁰).**

**Yêu cầu:** hãy so sánh giá trị của 2 số.

**Dữ liệu** gồm 2 dòng:
- Dòng đầu chứa số **A.**
- Dòng thứ 2 chứa số **B.**

**Kết quả** gồm 1 dòng duy nhất, chứa số **-1, 0** hoặc **1** lần lượt tương ứng với các trường hợp sau: **A < B, A = B, và A > B.**

**Ví dụ:**

| Input | Output |
|---|---|
| 12345678900000001<br>12345678900000000 | 1 |

**Giải**

Trong C++/Pascal, số đến 1000 chữ số không có kiểu số nào lưu được nên phải lưu dạng xâu. Python thì `int` lưu được, nhưng ta vẫn học cách làm trên xâu (dùng khi số quá dài để đổi sang `int`).

Viết hàm so sánh để mô phỏng việc so sánh giá trị của 2 số lớn này.

Chú ý:
- 98 < 123 nếu là kiểu số
- Nhưng '98' > '123' nếu là 2 xâu kí tự.

thêm chữ số '0' vào xâu ngắn hơn để 2 xâu có độ dài bằng nhau

**Code Python**

```python
import sys
a, b = sys.stdin.read().split()          # đọc dạng XÂU

# Cách 1: mô phỏng — thêm '0' vào đầu xâu ngắn hơn rồi so sánh xâu
n = max(len(a), len(b))
a2, b2 = a.zfill(n), b.zfill(n)          # zfill: thêm '0' bên trái cho đủ n ký tự
print(1 if a2 > b2 else (-1 if a2 < b2 else 0))

# Cách 2 (Python): so sánh độ dài trước, bằng nhau thì so sánh xâu — không cần đổi sang số
# Cách 3 (Python): x, y = int(a), int(b); print((x > y) - (x < y))
```

## 2. Cộng 2 số tự nhiên lớn (string)

### Bài 7. CONGSLN – Cộng số nguyên lớn

Cho 2 số tự nhiên **A, B**. Tính **A + B.**

**Input:** gồm 2 số tự nhiên **A, B (A, B ≤ 10¹⁰⁰⁰)**

**Output**: ghi tổng của **A, B.**

**Giới hạn:**
- **50%** test có **A, B ≤ 10¹⁶**
- **50%** test có **A, B ≤ 10¹⁰⁰⁰**

**Ví dụ:**

| Input | Output |
|---|---|
| 56<br>987 | 1043 |

**Giải, sub1**

Đọc hai số bằng `int(...)` và cộng bình thường (Python làm được luôn cả sub2).

**Giải, sub2**

Giữ hai số dạng xâu, viết hàm cộng để mô phỏng lại phép cộng.

Thực hiện cộng từng cặp chữ số từ phải qua trái theo hàng dọc.

**Code Python, sub2**

```python
import sys

def cong(a, b):
    n = max(len(a), len(b))
    a, b = a.zfill(n), b.zfill(n)
    nho = 0
    c = []
    for i in range(n - 1, -1, -1):           # cộng từ phải qua trái
        t = (ord(a[i]) - 48) + (ord(b[i]) - 48) + nho
        nho = t // 10
        c.append(chr(t % 10 + 48))
    if nho > 0:
        c.append("1")
    return "".join(reversed(c))              # gom list rồi đảo: tránh c = ch + c (O(n^2))

a, b = sys.stdin.read().split()
print(cong(a, b))
# Trong Python, cả bài chỉ cần: print(int(a) + int(b))
```

## 3. Phép nhân 1 số lớn (xâu) với số nguyên

### Bài 8. NHAN – Phép nhân

Cho 2 số nguyên dương **a, b (a ≤ 10¹⁰⁰⁰, b ≤ 10⁹)**. Tính **a * b**.

**Input**: gồm 2 số nguyên dương **a, b (a, b ≤ 10¹⁰⁰⁰).**

**Output**: ghi kết quả so sánh

**Ví dụ:**

| Input | Output |
|---|---|
| 1234<br>50 | 61700 |

**Giới hạn**:
- 75 % test có a ≤ 10⁹.
- 25% test không có ràng buộc gì thêm.

**giải, sub1**

Đọc a, b bằng `int(...)`, nhân bình thường.

**Giải, sub2**

Viết hàm nhân 1 số lớn (xâu) với 1 số nguyên, trả về kết quả là 1 số nguyên lớn (xâu).

Mô phỏng phép nhân hàng dọc. Lấy từng chữ số của số a từ phải qua trái, nhân với số b, lấy chữ số cuối vào kết quả, ghi nhớ phần còn lại sang cột tiếp theo

```
   123
*   45
-------
  5535
```

3 * 45 = 135, viết 5 nhớ 13

2 * 45 = 90, cộng 13 bằng 103, viết 3 nhớ 10

1 * 45 = 45, cộng 10 là 55

đáp án 5535

**Code Python**

```python
import sys

def mul(a, b):                               # a: xâu số lớn, b: số nguyên
    s = []
    carry = 0
    for j in range(len(a) - 1, -1, -1):
        x = (ord(a[j]) - 48) * b + carry
        carry = x // 10
        s.append(chr(x % 10 + 48))
    while carry:
        s.append(chr(carry % 10 + 48))
        carry //= 10
    res = "".join(reversed(s)).lstrip("0")
    return res or "0"                        # a hoặc b bằng 0

a, b = sys.stdin.read().split()
print(mul(a, int(b)))
# Trong Python: print(int(a) * int(b))
```

## 4. Cộng, nhân 2 số nguyên lớn

### Bài 9. CONGNHAN – Cộng nhân số nguyên lớn

Cho 2 số nguyên dương **a, b** có tối đa **1000** chữ số. Hãy tính tổng và tích của 2 số này.

**Input**: 2 số **a, b**

**Output:** tổng và tích.

**Ví dụ:**

| Input | Output |
|---|---|
| 123<br>45 | 168<br>5535 |

**giải**

sử dụng list để lưu từng chữ số của số cần tính toán. Trong code Python dưới đây list được lưu **đảo ngược** (hàng đơn vị ở chỉ số 0) để không phải thêm số 0 vào đầu và không phải đảo đi đảo lại như bản C++.

```
vector a[]   1   2   3
             0   1   2

vector b[]   0   4   5
             0   1   2

vector c[]   1   6   8
             0   1   2
```

cộng

```
            9   2   3     nhớ = 1
            0   9   8
        --------------
c[]  1  2   0   1
c[]  1  2   0   1   0
```

phép nhân

```
            6   7   8   9
                9   8   7
-------------------------
            8   8   8   3
        7   8   9   6
    5   3   9   9
-------------------------
          c[3]
```

**Code Python**

```python
import sys

def to_digits(s):                 # xâu -> list chữ số, ĐẢO NGƯỢC (hàng đơn vị ở chỉ số 0)
    return [ord(c) - 48 for c in reversed(s)]

def to_str(d):                    # list chữ số đảo ngược -> xâu, bỏ số 0 vô nghĩa ở đầu
    while len(d) > 1 and d[-1] == 0:
        d.pop()
    return "".join(map(str, reversed(d)))

def cong(a, b):
    n = max(len(a), len(b))
    c = []
    rem = 0
    for i in range(n):
        x = (a[i] if i < len(a) else 0) + (b[i] if i < len(b) else 0) + rem
        c.append(x % 10)
        rem = x // 10
    c.append(rem)
    return c

def nhan(a, b):
    c = [0] * (len(a) + len(b) + 1)  # tích có tối đa len(a) + len(b) chữ số
    for i, x in enumerate(a):
        if x == 0:
            continue
        for j, y in enumerate(b):
            c[i + j] += x * y        # cộng dồn, xử lý nhớ một lần ở cuối
    for i in range(len(c) - 1):
        c[i + 1] += c[i] // 10
        c[i] %= 10
    return c

m, n = sys.stdin.read().split()
a, b = to_digits(m), to_digits(n)
print(to_str(cong(a, b)))
print(to_str(nhan(a, b)))
# Trong Python: x, y = int(m), int(n); print(x + y); print(x * y)
```
