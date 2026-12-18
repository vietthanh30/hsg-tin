# VII. SỐ HỌC

> 🐍 **Bản Python** — đề bài, ví dụ và ý tưởng giải giữ nguyên theo Cẩm nang; code được viết lại bằng Python và đã chạy thử với ví dụ của đề. Code C++/Pascal gốc: [bản C++](../cpp/07-so-hoc.md).

> Bản gốc: [thuat_toan_NQV.pdf – trang 50](../thuat_toan_NQV.pdf#page=53)

## 1. Kiểm tra số chính phương

### Bài 31. CPHUONG – Kiểm tra số chính phương (k1.4)

**Số chính phương** là bình phương của một số nguyên. Ví dụ: 9 = 3² nên là số chính phương. 10 không phải số chính phương.

**Yêu cầu**: Cho số tự nhiên n. Cho biết n có phải số chính phương hay không?

**Input**: ghi số tự nhiên **n (n ≤ 10¹⁸)**

**Output**: kết luận theo yêu cầu đề bài.

**Ví dụ:**

| Input | Output |
|---|---|
| 9 | 9 la so chinh phuong |
| 10 | 10 khong la so chinh phuong |

- 50% test có **n ≤ 10⁹.**
- 50% test có **n ≤ 10¹⁸**

**Giải: căn bậc hai nguyên**

**sub 1**

```python
def ktcp(x):
    i = 1
    while i * i < x:
        i += 1
    return i * i == x
```

**sub 2**

n là số chính phương khi sqrt(n) là số nguyên.

sqrt(9) = 3

sqrt(10) = 3.1622776601

Dùng hàm làm tròn xuống để kiểm tra một số x có là số nguyên hay không?

Trong Python dùng **`math.isqrt(n)`**: trả về phần nguyên của căn bậc hai, **chính xác tuyệt đối** với số bao nhiêu chữ số cũng được. Không dùng `int(math.sqrt(n))`: với n ~ 10¹⁸, số thực `float` chỉ giữ ~16 chữ số nên có thể lệch 1.

**Code Python**

```python
import math
n = int(input())
x = math.isqrt(n)            # căn nguyên CHÍNH XÁC (Python >= 3.8); int(math.sqrt(n)) có thể lệch với n ~ 10^18
if x * x == n:
    print(n, "la so chinh phuong")
else:
    print(n, "khong la so chinh phuong")
```

## 2. Đếm số lượng số chinh phương ≤ n

### Bài 32. DSCP – Đếm số chính phương

Cho số **N ≤ 10¹⁸**. Cho biết có bao nhiêu số chính phương **≤ N.**

**Input**: ghi số nguyên dương **N (N ≤ 10¹⁸)**

**Output**: ghi số lượng số chính phương **≤ N.**

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 20 | 4 | 1, 4, 9, 16 |

**Giới hạn:**
- 50% test có **N ≤ 10⁸**
- 50% test không có ràng buộc gì thêm

**Cách đơn giản**

Lặp i từ 1 đến n

&nbsp;&nbsp;&nbsp;&nbsp;Kiểm tra i có là số chính phương

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Nếu có thì tăng biến đếm.

**Cách tối ưu**

Số lượng số chính phương ≤ n là isqrt(n)

isqrt(20) = 4

**Code Python**

```python
import math
print(math.isqrt(int(input())))
```

## 3. Cộng, nhân mod

- **(A + B) % C = ((A % C) + (B % C)) % C**
- **(A \* B) % C = ((A % C) \* (B % C)) % C**
- **A / B mod m = (A \* B^(m – 2)) mod m** (chỉ áp dụng khi gcd(B, m) = 1)
- (A/B) mod C = (A mod (BC)/B) mod C

### Bài 33. KCHUSO – Tìm k chữ số cuối cùng

Cho ba số nguyên dương **M, N , K**. Tìm **K** chữ số cuối cùng của **Mᴺ.**

**Input**: ba số nguyên dương **M, N , K. (0 < K ≤ 9, 0 ≤ M, N ≤ 10⁶)**

**Output**: **K** chữ số cuối của **Mᴺ.**

**Giới hạn:**
- 50% test có **M, N ≤ 10**
- 50% test không có ràng buộc gì thêm.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 2 10 2 | 24 | 2¹⁰ = 1024, hai chữ số cuối là 24. |

**Video**

video k chuso c https://youtu.be/TavQvYc_U-g

**Giải, sub1**

K chữ số cuối cùng của một số A là A %10ᵏ. Nên output bài toán là Mᴺ % 10ᵏ.

ví dụ: lấy 3 chữ số cuối của M = 2, N = 10. ta lấy 2¹⁰ % 10³ hay 1024 % 1000 được 024

tính Mᴺ, sau đó % 10ᴷ.

**giải, sub 2**

Áp dụng tính chất **(A \* B) % C = ((A % C) \* (B % C)) % C**

ví dụ: A = 10¹², B = 10¹⁵, C = 10³

cs = 10ᵏ

res = Mᴺ % cs = (Mᴺ⁻¹\*M) % cs = (Mᴺ⁻¹ % cs)\*(M % cs)) % cs;

```python
cs = 10 ** k
res = 1
for i in range(n):
    res = res * (M % cs) % cs
```

Chú ý trường hợp:

M = 2; N = 10; K = 3. tìm 3 chữ số cuối của 2¹⁰.

output là 024.

nhưng res cho ra là 24 vì 1024 mod 1000 = 24

Nếu kết quả res chưa đủ k chữ số ta thêm '0' vào trước.

**Code Python mẫu**

```python
import sys
m, n, k = map(int, sys.stdin.read().split())
d = 10 ** k
s = 1
for i in range(n):
    s = s * (m % d) % d          # giữ s < 10^k sau mỗi bước
print(str(s).zfill(k))           # thêm '0' vào trước cho đủ k chữ số
# Python có sẵn lũy thừa nhanh: s = pow(m, n, d)  — O(log n) thay vì O(n)
```

## 4. Tìm ước của số tự nhiên n

### Bài 34. TIMUOC – Đếm ước

cho số nguyên dương **n (n ≤ 10¹²). đếm số lượng ước số nguyên dương của n.**

**Ví dụ:**

| input | output | giải thích |
|---|---|---|
| 30 | 8 | <u>1 2 3 5</u> 6 10 15 30 |
| 36 | 9 | 1 2 3 4 6 9 12 18 36 |

**giới hạn:**
- 75% số test có **n ≤ 10⁶**
- 25% số test không có ràng buộc gì thêm

**giải**

timuoc c https://youtu.be/YV1U3zL6UoM

**sub1**

```python
d = 0
for i in range(1, n + 1):
    if n % i == 0:
        d += 1
print(d)
```

**sub2**

xét các ước của 30

```
1    2    3    5    |    6    10    15    30
```

nếu i là ước của n thì n / i cũng là ước.

xét các ước của **36**

```
1    2    3    4    |6    9    12    18    36
```

nếu i là ước của n thì n / i cũng là ước.

```python
import math
d = 0
r = math.isqrt(n)
for i in range(1, r + 1):
    if n % i == 0:
        d += 2                   # i và n // i
if r * r == n:
    d -= 1                       # số chính phương: i = n // i bị đếm 2 lần
```

*\* các số nguyên đều có số lượng ước số là chẵn, chỉ riêng số chính phương có số lượng ước là lẻ.*

**Code Python**

```python
import math
n = int(input())
r = math.isqrt(n)
d = 0
for i in range(1, r + 1):        # bắt đầu từ 1 (cặp ước 1 và n)
    if n % i == 0:
        d += 2
if r * r == n:
    d -= 1
print(d)
```

## 5. ucln & bcnn

### Bài 35. UCLN – Tìm ước chung lớn nhất

Tìm UCLN của 2 số nguyên dương **m** và **n**.

**Input**: 2 số **m** và **n (0 <= m, n <= 10¹⁸)**

**Output**:
- Dòng đầu là ước chung lớn nhất

**Ràng buộc:**
- 50% test có m, n ≤ 10⁹
- 50% test có m, n ≤ 10¹⁸

**Ví dụ:**

| Input | Output |
|---|---|
| 12 8 | 4 |

**giải**

https://youtu.be/TavQvYc_U-g

**sub 1**

lần lượt tìm các ước của m, n lưu vào mảng mm, nn

```
mm    1    2    3    4    6    12
nn    1    2    4    8
```

duyệt 2 mảng ngược từ lớn về bé, để tìm phần tử đầu tiên bằng nhau

**sub 2**

Dùng thuật toán Euclid để tìm ƯCLN
- ucln(a, b) = ucln(b, a % b)
- ucln(a, 0) = a

```python
def gcd(a, b):
    while b != 0:
        a, b = b, a % b
    return a
```

dùng hàm **math.gcd(x, y)** có sẵn trong Python để tìm ucln của 2 số x, y.

**Code Python**

```python
import math
m, n = map(int, input().split())
print(math.gcd(m, n))
```

### Bài 36. BCNN – Tìm bội chung nhỏ nhất

Tìm BCNN của 2 số nguyên dương m và n.

**Input**: 2 số m và n (0 <= m, n <= 10⁹)

**Output**: bội chung nhỏ nhất.

**Ví dụ:**

| Input | Output |
|---|---|
| 12 8 | 24 |

**giải**

**cách 1**

NX: m \* n chắc chắn là 1 bội chung của m và n. nên bcnn ≤ m \* n.

tìm các bội của số m và ≤ m \* n lưu vào mảng mm

tìm các bội của số n và ≤ m \* n lưu vào mảng nn

tìm phần tử chung bằng nhau, nhỏ nhất.

**cách 2**

lcm(a, b) = (a \* b) / gcd(a, b) = (a / gcd(a, b)) \* b

**Code Python**

```python
import math
m, n = map(int, input().split())
g = math.gcd(m, n)
print(m // g * n if g else 0)    # chia trước rồi nhân; Python >= 3.9 có math.lcm(m, n)
```

## 6. Kiểm tra nguyên tố

### Bài 37. KTNT – Kiểm tra nguyên tố

Số nguyên tố là số chỉ có 2 ước là 1 và chính nó. Ví dụ: 5, 19, 31, … là các số nguyên tố. 15, 24, không là số nguyên tố.

Cho số nguyên dương **n (n ≤ 10¹²).** cho biết **N** có là số nguyên tố không?

**Giới hạn**
- 50% test có **n ≤ 10⁶.**
- 50% test có **n ≤ 10¹².**

**Ví dụ:**

| Input | Output |
|---|---|
| 30 | khong |
| 31 | co |

**giải**

https://youtu.be/sLxIXWjqOQ0

số nguyên tố là số chỉ có đúng 2 ước là 1 và chính nó hay là số <u>không có ước nào lớn hơn 1 và nhỏ hơn nó.</u>

**sub1:**

duyệt i từ 2 đến n – 1 xem n có chia hết cho số i nào không?

**sub2:**

duyệt i từ 2 đến sqrt(n)

**code**

```python
import math
def ktnt(x):
    if x < 2:
        return False
    for i in range(2, math.isqrt(x) + 1):
        if x % i == 0:
            return False
    return True

print("co" if ktnt(int(input())) else "khong")
```

**code cải tiến**

```python
import math
def ktnt(a):                     # chỉ thử các số dạng 6k ± 1
    if a < 2:
        return False
    if a == 2 or a == 3:
        return True
    if a % 2 == 0 or a % 3 == 0:
        return False
    for j in range(5, math.isqrt(a) + 1, 6):
        if a % j == 0 or a % (j + 2) == 0:
            return False
    return True

print("co" if ktnt(int(input())) else "khong")
```

## 7. Sàng nguyên tố

### Bài 38. PNUMBER – Tìm số nguyên tố

Hãy tìm tất cả các số nguyên tố trong đoạn **[A, B]** .

**Input:** Gồm 2 số nguyên **A** và **B** cách nhau bởi 1 dấu cách **(1 ≤ A ≤ B ≤ 2.10⁶) .**

**Output:** Ghi ra tất cả các số nguyên tố trong đoạn **[A, B].** Mỗi số trên 1 dòng .

**Giới hạn:**
- I. 75% test có 1 <= A <= B <= 10⁵.
- II. 25% test không có ràng buộc gì thêm

**Ví dụ**

| Input | Output |
|---|---|
| 1 10 | 2<br>3<br>5<br>7 |

**Giải – SÀNG**

https://youtu.be/xz4pemSALZo

**sub 1**

viết hàm ktnt(x) để kiểm tra các số từ A -> B.

```python
for i in range(A, B + 1):
    if ktnt(i):
        print(i)
```

**sub 2**

Thuật toán "Sàng nguyên tố" dùng để kiểm tra tính nguyên tố của các số trong phạm vi từ 1 đến max (khoảng 10⁷).

Sau khi chạy thuật toán, ta được mảng **p[]** với

**p[i]** &nbsp;&nbsp;= **0** nếu **i** là nguyên tố,

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;= 1 nếu không phải nguyên tố.

```
p[]   1    0    0    1    0    1    0    1    1    1     0     1    …
      1    2    3    4    5    6    7    8    9    10    11    12   …
```

Ý tưởng thuật toán sàng nguyên tố: với mỗi số nguyên tố i, ta duyệt qua các bội j của i và đánh dấu không phải nguyên tố.

```python
def sang(maxx):
    p = bytearray(maxx + 1)      # p[i] = 0: nguyên tố; 1: không nguyên tố
    p[0] = p[1] = 1
    i = 2
    while i * i <= maxx:
        if p[i] == 0:
            for j in range(i * i, maxx + 1, i):
                p[j] = 1
        i += 1
    return p
```

Thực hiện sàng nguyên tố tới b, lặp i từ a → b và dùng mảng p[] để kiểm tra i có là nguyên tố không?

**Code Python mẫu**

Python chậm với vòng `for` đánh dấu từng bội. Mẹo: gán **cả dãy bội** bằng một lệnh cắt lát `p[i*i::i] = ...` — chạy bằng C, sàng tới 10⁷ chỉ mất dưới 1 giây.

```python
import sys, os

def sang(maxx):
    p = bytearray(maxx + 1)
    p[0] = p[1] = 1
    i = 2
    while i * i <= maxx:
        if p[i] == 0:
            # gán cả dãy bội i*i, i*i+i, ... trong MỘT lệnh: nhanh gấp nhiều lần vòng for
            p[i * i::i] = b"\x01" * len(range(i * i, maxx + 1, i))
        i += 1
    return p

def main():
    if os.path.exists("PNUMBER.inp"):
        sys.stdin = open("PNUMBER.inp", "r")
        sys.stdout = open("PNUMBER.out", "w")
    a, b = map(int, sys.stdin.read().split())
    p = sang(b)
    print("\n".join(str(i) for i in range(a, b + 1) if p[i] == 0))

main()
```

## 8. Sàng – tìm số lượng ước ()

### Bài 39. TONGSLUOC – Tổng số lượng ước

Cho dãy **N** số nguyên **a₁, a₂, …, a_N**. Gọi **d(i)** là số lượng ước của số nguyên **i**.

Hãy tính tổng **S = d(a₁) + d(a₂) + … + d(a_N).**

**Input**

Dòng 1 là số nguyên dương N (N ≤ 10⁶)

Dòng 2 là N số a1, a2, …, aN (1 ≤ aᵢ ≤ 10⁶)

Output: tổng S.

**Giới hạn:**

50% test có **N ≤ 10³.**

50% test có N ≤ 10⁶.

Ví dụ:

| Input | Output | Giải thích |
|---|---|---|
| 3<br>2 6 24 | 14 | d(2) = 2<br>d(6) = 4<br>d(24) = 8<br>S = 14 |

**giải, sub1**

Dùng thuật toán đếm số lượng ước.

**giải, sub2**

Cải tiến thuật toán sàng nguyên tố để tính mảng d

với d[i] = số lượng ước của số i.

(Code C++ gốc của phần này cho vòng trong chạy tới `j <= n` — số phần tử của dãy — đúng ra phải là `j <= maxx`. Bản Python dưới đây đã sửa.)

**code**

```python
import sys

def sang(maxx):
    d = [0] * (maxx + 1)
    i = 1
    while i * i <= maxx:
        d[i * i] += 1                            # ước i ghép với chính nó
        for j in range(i * i + i, maxx + 1, i):  # j = i * k với k > i: cặp ước (i, k)
            d[j] += 2
        i += 1
    return d

def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = list(map(int, data[1:1 + n]))
    d = sang(max(a))
    print(sum(d[x] for x in a))

main()
```

Vòng `for` lồng nhau ở trên làm khoảng 7·10⁶ phép cộng — chạy được nhưng dễ sát giới hạn thời gian trên máy chấm chậm hoặc Python bản cũ. **Cách gọn hơn trong Python:** tổng S = d(a₁) + … + d(a_N) cũng bằng tổng, theo mọi k, của *số phần tử của dãy chia hết cho k*. Đếm `cnt[v]` = số lần giá trị v xuất hiện, thì số phần tử chia hết cho k là `sum(cnt[k::k])` — phép cắt lát và `sum` chạy bằng C:

```python
import sys

def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = list(map(int, data[1:1 + n]))
    M = max(a)
    cnt = [0] * (M + 1)
    for x in a:
        cnt[x] += 1
    # S = tổng d(a_i) = tổng theo k của (số phần tử chia hết cho k)
    # cnt[k::k] là list các cnt[k], cnt[2k], ... — sum chạy bằng C nên rất nhanh
    print(sum(sum(cnt[k::k]) for k in range(1, M + 1)))

main()
```

## 9. Sàng trên đoạn ()

### Nhà toán học

Một nhà toán học đang làm việc với các số nguyên tố cần sự giúp đỡ của bạn. Cụ thể, nhà toán học có **T** câu hỏi, mỗi câu hỏi là một cặp số **L** và **R**, bạn cần trả lời số lượng số nguyên tố nằm trong đoạn **[L, R]**, tính cả hai đầu. Nhận thấy các coder của lớp **chuyentin.pro** có khả năng trả lời được câu hỏi này, nhà Toán học nhờ các bạn trợ giúp. Các bạn hãy giúp nhà Toán học nhé.

**Yêu cầu**: Hãy viết chương trình trả lời các truy vấn của nhà Toán học.

**Input**
- Dòng đầu chứa số nguyên dương **T (1 ≤ T ≤ 1000)** là số truy vấn.
- **T** dòng tiếp theo, mỗi dòng ghi hai số nguyên dương, dòng thứ **i + 1** ghi cặp số **Lᵢ, Rᵢ (1 ≤ Lᵢ ≤ Rᵢ ≤ 10⁹)** là các tham số của truy vấn thứ **i.**
- Tổng độ dài của các đoạn truy vấn không vượt quá **10⁶.**

**Output**: gồm **T** dòng, dòng thứ **i** chứa một số nguyên là câu trả lời của truy vấn thứ **i**

**Ràng buộc**: 50% số điểm của bài tương ứng với các test có **Lᵢ, Rᵢ ≤ 10⁵** và tổng độ dài các đoạn truy vấn không vượt quá **10⁵.**

**Ví dụ:**

| Input | Output |
|---|---|
| 2<br>1 50<br>10000000 10000050 | 15<br>1 |

**Tóm tắt**

*Tìm số lượng số nguyên tố nằm trong đoạn [L; R] (1 ≤ L ≤ R ≤ 10⁹)*

**giải, sàng trên đoạn, 2019 olp304 k10**

với mỗi đoạn sử dụng cách sàng nguyên tố trên đoạn số nguyên để đếm số số nguyên tố

link cách sàng nguyên tố trên đoạn: https://vnoi.info/wiki/translate/he/Number-Theory-2

dánh dấu các số nguyên tố trong đoạn [L; R]

p[i] = true nếu (i + L) là số nguyên tố.

L = 1e7; R = 1e7 + 50;

bool p[51];

p[0] lưu tính nguyên tố của số 1e7

khởi tạo tất cả là true

với mỗi số nguyên i, thì các bội của i trong đoạn [L; R] được gán false

**Code Python mẫu**

```python
import sys, math

def main():
    data = sys.stdin.buffer.read().split()
    t = int(data[0])
    # các số nguyên tố <= sqrt(10^9) ~ 31623: sàng thường
    LIM = 31623
    s = bytearray([1]) * (LIM + 1)
    s[0] = s[1] = 0
    for i in range(2, math.isqrt(LIM) + 1):
        if s[i]:
            s[i * i::i] = bytes(len(range(i * i, LIM + 1, i)))
    primes = [i for i in range(2, LIM + 1) if s[i]]

    out = []
    for q in range(t):
        l, r = int(data[1 + 2 * q]), int(data[2 + 2 * q])
        p = bytearray([1]) * (r - l + 1)     # p[i] = 1 nếu (l + i) là số nguyên tố
        for i in primes:
            if i * i > r:
                break
            start = max(i * i, (l + i - 1) // i * i)   # bội đầu tiên của i trong [l, r], >= i*i
            if start <= r:
                p[start - l::i] = bytes(len(range(start, r + 1, i)))
        if l == 1:
            p[0] = 0
        out.append(p.count(1))               # đếm bằng hàm có sẵn
    print("\n".join(map(str, out)))

main()
```

## 10. Phân tích thừa số nguyên tố

### Bài 40. TSNT – Phân tích thừa số nguyên tố

Cho số nguyên dương **N**. Hãy phân tích số **N** thành tích của các số thừa số nguyên tố.

**Input**: số nguyên dương **N (N ≤ 10¹⁴)**

**Output:** các thừa số nguyên tố theo thứ tự tăng dần.

**Ví dụ:**

| Input | Output |
|---|---|
| 100 | 2 2 5 5 |
| 101 | 101 |

**giải 1**

Làm theo cách phân tích thừa số nguyên tố được học ở lớp 6

vd: n = 600

```
n     |    i
-----------------
600   |    2
300   |    2
150   |    2
75    |    3
25    |    5
5     |    5
1     |
```

Ta tìm từng thừa số i của n bằng cách Lặp từ i:=2 đến sqrt(n), nếu n chia hết cho i, ta chia n cho i nhiều lần đến khi không còn chia hết và chuyển qua số i tiếp theo. Mỗi lần chia ta xuất i.

```python
def pt_thua_so(n):
    i = 2
    while i * i <= n:            # so sánh i*i <= n thay cho i <= sqrt(n): không dùng số thực
        while n % i == 0:
            print(i, end=" ")
            n //= i
        i += 1
    if n > 1:
        print(n, end="")
    print()
```

**Code Python**

N ≤ 10¹⁴ thì √N = 10⁷: khi N là số nguyên tố, vòng `while` phải chạy hết 10⁷ lần — với Python là khoảng 1 giây hoặc hơn tùy máy. Tách riêng thừa số 2 rồi chỉ thử các số lẻ giúp nhanh gấp đôi; muốn nhanh hơn nữa thì sàng trước các số nguyên tố ≤ 10⁷ (mẹo cắt lát ở bài PNUMBER) và chỉ thử chia cho chúng (~665 nghìn số).

```python
import sys, os

def pt_tsnt(n):
    res = []
    while n % 2 == 0:            # tách riêng thừa số 2, sau đó chỉ thử số lẻ: nhanh gấp đôi
        res.append(2)
        n //= 2
    i = 3
    while i * i <= n:
        while n % i == 0:
            res.append(i)
            n //= i
        i += 2
    if n > 1:
        res.append(n)
    return res

def main():
    if os.path.exists("tsnt.inp"):
        sys.stdin = open("tsnt.inp", "r")
        sys.stdout = open("tsnt.out", "w")
    print(*pt_tsnt(int(sys.stdin.read())))

main()
```

## 11. Phân tích thừa số nguyên tố bằng sàng

### Bài 41. PTNS – Phân tích nhiều số

Cho dãy số **a₁, a₂, …, a_N (N ≤ 10⁵; aᵢ ≤ 5\*10⁶).** Hãy cho biết phần tử **aᵢ** nào khi phân tích thừa số nguyên tố thì có tổng số mũ của các thừa số lớn nhất.

**Input:**
- Dòng đầu ghi số nguyên dương **N (1 ≤ N ≤ 10⁶)**
- Dòng sau ghi **N** số nguyên dương **a₁, a₂, …, a_N (2 ≤ aᵢ ≤ 5\*10⁶)**

**Output**: ghi tổng số mũ lớn nhất tìm được.

**Giới hạn:**
- 50% số test có **n ≤ 10³.**
- 50% số test không có ràng buộc gì thêm.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 5<br>8 9 10 81 100 | 4 | 8 = 2³<br>9 = 3²<br>10 = 2¹ . 5¹<br>81 = 3⁴<br>100 = 2². 5² |

**giải**

cải tiến lại thuật toán sàng nguyên tố.

p[i] = ước số nguyên tố nhỏ nhất của i

vd: p[6] = 2, p[35] = 5

Khi đã có p[], phân tích n chỉ cần chia liên tiếp: n → n / p[n] → … → 1, số bước chính là tổng số mũ.

(Code C++ gốc chỉ sàng tới 10⁶ trong khi aᵢ ≤ 5·10⁶. Bản Python sàng tới max(aᵢ). Mảng 5·10⁶ phần tử dùng `array("i")` cho đỡ tốn bộ nhớ, và gán các bội bằng cắt lát — duyệt số nguyên tố từ **lớn tới nhỏ** để ước nhỏ nhất được ghi sau cùng.)

**Code Python**

```python
import sys
from array import array

def sang(maxx):
    """p[i] = ước nguyên tố nhỏ nhất của i (p[i] = i nếu i nguyên tố)."""
    p = array("i", range(maxx + 1))
    nho = bytearray([1]) * (int(maxx ** 0.5) + 2)        # sàng nhỏ để lấy các số nguyên tố <= sqrt
    ds = []
    for i in range(2, len(nho)):
        if nho[i]:
            ds.append(i)
            nho[i * i::i] = bytes(len(range(i * i, len(nho), i)))
    # gán từ số nguyên tố LỚN tới NHỎ: số nhỏ ghi đè sau cùng -> còn lại ước nhỏ nhất
    for i in reversed(ds):
        k = len(range(i * i, maxx + 1, i))
        p[i * i::i] = array("i", [i]) * k
    return p

def ptts(n, p):                 # tổng số mũ khi phân tích n
    d = 0
    while n > 1:
        d += 1
        n //= p[n]
    return d

def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = set(map(int, data[1:1 + n]))      # chỉ cần xét mỗi giá trị một lần
    p = sang(max(a))                      # sàng tới max(a) (<= 5*10^6)
    print(max(ptts(x, p) for x in a))

main()
```

## 12. Đếm số lượng ước

nếu số tự nhiên N khi phân tích thừa số nguyên tố có dạng:

N = p1^k1 \* p2^k2 \* … \* px^kx

thì số lượng ước của N là

SL = (k1 + 1) \* (k2 + 1) \* … \* (kx + 1)

vd: n = 600

```
n     |    i
-----------------
600   |    2
300   |    2
150   |    2
75    |    3
25    |    5
5     |    5
1     |
```

600 = 2³ \* 3¹ \* 5²

có số lượng ước là (3 + 1)\*(1+1)\*(2+1) = 24

## 13. Đếm số lượng thừa số x trong N! (k3.2)

### Bài 42. CHUSO0 – Đếm chữ số 0 tận cùng của N!

Cho số nguyên dương **N**. Hãy đếm số lượng chữ số **0** tận cùng của **N!.**

Ví dụ: **N = 10**, ta có **10! = 3628800**, có **2** chữ số **0** tận cùng.

**Input**: số nguyên dương **N (N ≤ 10⁵)**

**Output**: số lượng chữ số **0** tận cùng của **N!**

**Giới hạn:**
- 50% test có N ≤ 20.
- 50% test có N ≤ 10⁵.

**Ví dụ:**

| Input | Output |
|---|---|
| 10 | 2 |

**Thuật toán SOHOC**

**sub 1**

Tính N!, dùng phép %10, /10 để đếm số lượng chữ số 0 đứng cuối

**sub 2**

Trong dãy tích n!=1\*2\*3\*…\*n nếu có 1 thừa số 5 sẽ nhân với 1 thừa số 2 để tạo ra thừa số 10 (1 chữ số 0). Vì số lượng thừa số 2 nhiều hơn thừa số 5, nên ta chỉ cần đếm số thừa số 5 để biết tạo được bao nhiêu số 0.

Vd: 27! = 1.2.3.(2.2).**5**.(3.2).7.8.9.(2.**5**).11.12.13.14.(3.**5**).16.17.18.19.(4.**5**).21.22.23.24.(**5.5**).26.27 có 6 thừa số 5 nên 27! có 6 chữ số 0 ở cuối.

<u>**Cài đặt**</u>

Viết hàm **dem(x)** → trả về số thừa số 5 mà số x phân tích được. Vd dem(600) → 3 vì 600 = 2.2.5.5.5 chứa 3 thừa số 5.

```python
def dem(x):
    d = 0
    while x % 5 == 0:
        x //= 5
        d += 1
    return d
```

Lặp i từ 1 → n, mỗi số i đếm số thừa số 5 i phân tích được và cộng dồn vào biến res.

```python
res = 0
for i in range(1, n + 1):
    res += dem(i)
```

**tối ưu hơn**

234! có bao nhiêu thừa số 5

từ 1 đến 234 có 234 / 5 = 46 số chia hết cho 5, mỗi số này sẽ đóng góp 1 thừa 5

từ 1 đến 234 có 234 / 25 = 9 số chia hết cho 25, mỗi số này sẽ cung cấp thêm 1 thừa số 5 nữa

từ 1 đến 234 có 234 / 125 = 1 số chia hết cho 125, số này cung cấp thêm 1 thừa số 5

từ 1 đến 234 có 234 / 625 = 0

tổng số thừa số 5 là 46 + 9 + 1 = 56 (thừa số)

tổng quát, số thừa số x trong N! là

N/x + N/x² + N/x³ + … + N/xᵏ (N/xᵏ = 0) — các phép chia đều là chia nguyên (`//` trong Python)

```python
s = 0
y = x
while N // y > 0:
    s += N // y
    y *= x
```

Code theo cách tối ưu (đủ 100%, chạy được cả với N rất lớn):

```python
n = int(input())
s, y = 0, 5
while n // y > 0:
    s += n // y
    y *= 5
print(s)
```

**Code Python mẫu** (theo cách đếm từng số)

```python
import sys, os

def dem(x):                     # số thừa số 5 của x
    d = 0
    while x % 5 == 0:
        x //= 5
        d += 1
    return d

def main():
    if os.path.exists("chuso0.inp"):
        sys.stdin = open("chuso0.inp", "r")
        sys.stdout = open("chuso0.out", "w")
    n = int(sys.stdin.read())
    res = 0
    for i in range(1, n + 1):
        res += dem(i)
    print(res)

main()
```

## 14. Tìm ước chính phương lớn nhất

### Bài 43. UOCCP – Tìm ước chính phương lớn nhất

Cho số nguyên dương N (N ≤ 10¹²). Tìm ước chính phương lớn nhất của N.

Input: số nguyên dương N.

Output: số lượng số chính phương ≤ N.

| Input | Output | Giải thích |
|---|---|---|
| 48 | 16 | 16 = 4². |

**giải**

**cách 1**

duyệt qua các ước u của N, kiểm tra u có là chính phương không để cập nhật max

```python
import math
n = int(input())
maxx = 0
for i in range(1, math.isqrt(n) + 1):
    if n % i == 0:
        for u in (i, n // i):                   # hai ước i và n / i
            r = math.isqrt(u)
            if r * r == u and u > maxx:
                maxx = u
print(maxx)
```

**cách 2**

phân tích N thành thừa số nguyên tố

N = p1^k1 \* p2^k2 \* … \* px^kx

với các ki là số chẵn thì ta nhân pi^ki vào biến kết quả res.

nếu ki là số lẻ thì ta nhân pi^(ki – 1) vào res

ví dụ:

4200 = 2³ \* 3¹ \* 5² \* 7 = 2² . 2 . 3 . 5² . 7 = (2 . 5)² . 2 . 3. 7

res = 2² \* 3⁰ \* 5² \* 7⁰ = 100

**code**

```python
def uoc_cp_lon_nhat(n):
    res = 1
    i = 2
    while i * i <= n:
        d = 0
        k = 1
        while n % i == 0:
            n //= i
            k *= i
            d += 1
        res *= k if d % 2 == 0 else k // i      # số mũ lẻ: bớt đi 1
        i += 1
    return res                  # phần n > 1 còn lại có số mũ 1 -> không nhân

print(uoc_cp_lon_nhat(int(input())))
```

## 15. Tìm BCNN dưới dạng tích thừa số nguyên tố

Cho dãy a1, a2, …, aN (ai ≤ 10⁶). Gọi P là BCNN(a1, a2, …, aN). Phân tích P thành thừa số nguyên tố.

| Input | Output | Giải thích |
|---|---|---|
| 5<br>8 6 10 50 12 | 2 2 2 3 5 5 | BCNN(4, 6, 10, 50, 36) = 600 |
| 4<br>1000000 999999 999997 999995 | | |

**giải**

sub 1

bcnn(a, b, c) = bcnn(bcnn(a, b), c)

```python
p = bcnn(a[1], a[2])
for i in range(3, n + 1):
    p = bcnn(p, a[i])
```

phân tích p thành thừa số nguyên tố

sub 2

áp dụng thuật toán tìm bcnn của lớp 6

```
8  =  2³
6  =  2 . 3
10 =  2 .      5
50 =  2 .      5²
12 =  2² . 3
BCNN = 2³ . 3 . 5² = 600
```

dùng phân tích thừa số nguyên tố bằng sàng: với mỗi thừa số nguyên tố q, số mũ của q trong BCNN là **số mũ lớn nhất** của q trong các aᵢ.

**Code Python (sub 2)**

```python
import sys
from collections import Counter

def sang(maxx):                  # p[i] = ước nguyên tố nhỏ nhất của i
    p = list(range(maxx + 1))
    i = 2
    while i * i <= maxx:
        if p[i] == i:
            for j in range(i * i, maxx + 1, i):
                if p[j] == j:
                    p[j] = i
        i += 1
    return p

def main():
    data = sys.stdin.read().split()
    n = int(data[0])
    a = list(map(int, data[1:1 + n]))
    p = sang(max(a))
    mu = Counter()               # mu[q] = số mũ lớn nhất của thừa số q trong các a[i]
    for x in a:
        c = Counter()
        while x > 1:
            c[p[x]] += 1
            x //= p[x]
        for q, k in c.items():
            mu[q] = max(mu[q], k)
    print(*[q for q in sorted(mu) for _ in range(mu[q])])

main()
```
