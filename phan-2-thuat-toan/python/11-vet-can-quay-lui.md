# XI. VÉT CẠN QUAY LUI

> 🐍 **Bản Python** — đề bài, ví dụ và ý tưởng giải giữ nguyên theo Cẩm nang; code được viết lại bằng Python và đã chạy thử với ví dụ của đề. Code C++/Pascal gốc: [bản C++](../cpp/11-vet-can-quay-lui.md).

> Bản gốc: [thuat_toan_NQV.pdf – trang 95](../thuat_toan_NQV.pdf#page=98)

## 1. vét for (a1)

### Bài 55. RUTTIEN1 – Rút tiền 1

Một máy ATM có **4** loại tiền với mệnh giá **a** đồng, **b** đồng, **c** đồng, **d** đồng số lượng không giới hạn. Hãy liệt kê tất cả các cách rút được **m** đồng với **4** loại tiền nói trên.

Ví dụ: **m = 5** đồng, ta có **4** loại tiền với mệnh giá **1** đồng, **2** đồng, **3** đồng, **4** đồng thì một cách đổi hợp lệ là: **1** tờ **1** đồng, **2** tờ **2** đồng, **0** tờ **3** đồng, **0** tờ **4** đồng.

**Input**: 5 số **m, a, b, c, d (0 ≤ m ≤ 100, 1 ≤ a, b, c, d ≤ m)**

**Output**:
- Mỗi dòng thể hiện một cách đổi gồm 4 số **x₁, x₂, x₃, x₄** tương ứng với số tờ mệnh giá **a, b, c, d** đồng.
- Dòng cuối cùng in số cách đổi. (nếu chấm bài chỉ in dòng cuối)

**Ví dụ:**

| Input | Output |
|---|---|
| 5 1 2 3 4 | 0 1 1 0<br>1 0 0 1<br>1 2 0 0<br>2 0 1 0<br>3 1 0 0<br>5 0 0 0<br>6 |

**Giải VETFOR**

https://youtu.be/01ACxYIuOr4

<u>**Thuật toán**</u>

Ta sử dụng chiến lược vét cạn: xét tất cả các trường hợp có thể.

Xét tất cả các giá trị có thể của x₁

&nbsp;&nbsp;&nbsp;&nbsp;Với mỗi x₁, xét tất cả giá trị có thể của x₂

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Với mỗi x₁, x₂, xét tất cả giá trị có thể của x₃

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Với mỗi x₁, x₂, x₃ xét tất cả giá trị có thể của x₄

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Nếu bộ (x₁, x₂, x₃, x₄) thỏa điều kiện thì in ra 1 cách.

```python
dem = 0
for x1 in range(m // a + 1):
    for x2 in range(m // b + 1):
        for x3 in range(m // c + 1):
            for x4 in range(m // d + 1):
                if x1 * a + x2 * b + x3 * c + x4 * d == m:
                    print(x1, x2, x3, x4)
                    dem += 1
```

Đặc điểm của bài toán:

&nbsp;&nbsp;&nbsp;&nbsp;+ Nghiệm là một tập x = (x₁, x₂, x₃, x₄).

&nbsp;&nbsp;&nbsp;&nbsp;+ Thành phần xᵢ có một tập hữu hạn các khả năng Sᵢ.

&nbsp;&nbsp;&nbsp;&nbsp;+ Điều kiện nghiệm

Chi phí của thuật toán là (m div a)\*(m div b)\*(m div c)\*(m div d).

Ta nhận thấy chiến lược vét cạn có ưu điểm là đơn giản và có thể tìm ra tất cả các kết quả dễ dàng. Tuy nhiên nhược điểm lớn nhất là chi phí quá lớn do phải xét tất cả các khả năng của từng thành phần. Để giảm bớt chi phí, người ta thường đặt vào thuật các các "cận" để giảm bớt số khả năng phải xét của từng thành phần, do đó giúp giảm độ phức tạp của thuật toán.

```python
dem = 0
for x1 in range(m // a + 1):
    for x2 in range((m - x1 * a) // b + 1):
        for x3 in range((m - x1 * a - x2 * b) // c + 1):
            con_lai = m - x1 * a - x2 * b - x3 * c
            if con_lai % d == 0:              # x4 được tính thẳng, không cần vòng lặp thứ 4
                x4 = con_lai // d
                print(x1, x2, x3, x4)
                dem += 1
```

**Code Python mẫu**

```python
import sys, os

def main():
    if os.path.exists("RUTTIEN1.inp"):
        sys.stdin = open("RUTTIEN1.inp", "r")
        sys.stdout = open("RUTTIEN1.out", "w")
    m, a, b, c, d = map(int, sys.stdin.read().split())
    out = []
    for x1 in range(m // a + 1):
        for x2 in range((m - x1 * a) // b + 1):
            for x3 in range((m - x1 * a - x2 * b) // c + 1):
                con_lai = m - x1 * a - x2 * b - x3 * c
                if con_lai % d == 0:
                    out.append(f"{x1} {x2} {x3} {con_lai // d}")
    out.append(str(len(out)))          # dòng cuối: số cách (khi chấm chỉ in dòng này)
    print("\n".join(out))

main()
```

## 2. Vét quay lui

### Bài 56. ---- RUTTIEN2 – Rút tiền 2 (t11d2)

Có **n** loại tiền với mệnh giá **a₁** đồng, **a₂** đồng, …, **aₙ** đồng. số lượng không giới hạn. Hãy liệt kê tất cả các cách đổi **m** đồng với **n** loại tiền nói trên.

**Input:**
- dòng đầu gồm 2 số **m** và **n (0 ≤ m ≤ 100; 1 ≤ n ≤ 10)**
- **n** dòng sau, dòng thứ i là một số nguyên dương biểu diễn mệnh giá loại tiền thứ **i. (0 < aᵢ ≤ m)**

**Output**: xuất ra số cách đổi.

| Input | Output |
|---|---|
| 5 4<br>1<br>2<br>3<br>4 | 6 |

**Giải LIETKE**

Tìm bộ (x₁, x₂, …, xₙ) với xi là số tờ tiền có mệnh giá ai sao cho x₁\*a₁+x₂\*a₂+…xₙ\*aₙ = m

**2. Nghe giảng:** https://youtu.be/G9FO7VDzGmQ

Ta cũng sử dụng chiến lược vét cạn như bài trên. Một cách chọn là một tập x = (x₁, x₂, …, xₙ). xᵢ là số lượng của loại tiền thứ i. Ta sử dụng chiến lược vét cạn.

> Xét tất cả các giá trị có thể của x₁
> &nbsp;&nbsp;&nbsp;&nbsp;Với mỗi x₁, xét tất cả giá trị có thể của x₂
> &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Với mỗi x₁, x₂, xét tất cả giá trị có thể của x3
> &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;…..
> &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Với mỗi x₁, x₂, …, xₙ₋₁ xét tất cả giá trị có thể của xₙ
> &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Nếu bộ (x₁, x₂, …, xₙ) thỏa điều kiện thì được 1 cách.

Tuy nhiên ta không thể sử dụng n vòng for lồng nhau như bài trên để cài đặt thuật toán. Một cách sử dụng đệ quy như sau (gán lại biến toàn cục `s`, `d` trong hàm phải khai báo `global`):

```python
def vet(i):                    # vét các giá trị mà x[i] có thể nhận
    global s, d
    for j in range((m - s) // a[i] + 1):
        x[i] = j
        s += j * a[i]          # ghi nhận x[i], cập nhật tổng tiền s
        if i == n:             # đã ghi nhận thành phần cuối cùng x[n]
            if s == m:
                d += 1
        else:
            vet(i + 1)         # chuyển qua thành phần tiếp theo
        s -= j * a[i]          # bỏ khả năng j hiện tại, thử j mới
```

Tổng quát, thuật toán vét cạn thường được dùng bằng mô hình đệ quy như sau (khung, các hàm bên trong tùy bài):

```python
def vet(i):                    # xây dựng thành phần thứ i
    for xi in tap_kha_nang(i):
        ghi_nhan(i, xi)
        if tim_thay_nghiem():
            dua_ra_nghiem()
        else:
            vet(i + 1)
        bo_ghi_nhan(i, xi)
```

Để sử dụng thuật toán quay lui vét cạn, ta phải :
- Tìm cách biểu diễn nghiệm của bài toán dưới dạng một dãy các phần tử.
- Ở mỗi lần xây dựng thành phần thứ i. Ta phải xác định tập các khả năng Si của nó.
- Tìm điều kiện để một dãy đã chọn là nghiệm của bài toán.

**Code Python mẫu**

```python
import sys, os

def main():
    if os.path.exists("RUTTIEN2.inp"):
        sys.stdin = open("RUTTIEN2.inp", "r")
        sys.stdout = open("RUTTIEN2.out", "w")
    data = list(map(int, sys.stdin.read().split()))
    m, n = data[0], data[1]
    a = [0] + data[2:2 + n]            # a[1..n]
    d = 0

    def vet(i, s):                     # truyền s làm tham số: khỏi cần biến toàn cục và bước "trừ lại"
        nonlocal d
        for j in range((m - s) // a[i] + 1):
            s2 = s + j * a[i]
            if i == n:
                if s2 == m:
                    d += 1
            else:
                vet(i + 1, s2)

    vet(1, 0)
    print(d)

main()
```

(a₁, a₂, .., aₘ)

(1, 3, 5, 2, 4)

[0,0,0,0,1] → {4}

[1,0,1,1,0] → {1, 5, 2}

### Bài 57. RUTTIEN3 – Rút tiền 3

Trong máy ATM chỉ còn đúng n tờ tiền mệnh giá **a₁, a₂, …, aₙ** đồng. Hãy cho biết có bao nhiêu cách để có thể rút được **m** đồng.

**Input:**
- Dòng đầu gồm 2 số **m** và **n (0 ≤ m ≤ 1000; 1 ≤ n ≤ 50)**
- **n** dòng sau, dòng thứ **i** là một số nguyên dương biểu diễn mệnh giá tờ tiền thứ **i. (0 < aᵢ ≤ m)**

**Output**: xuất ra số cách rút.

| Input | Output |
|---|---|
| 390 10<br>200<br>10<br>20<br>20<br>50<br>50<br>50<br>50<br>100<br>100 | 16 |

**giải**

https://youtu.be/YALGVg1JTsY

<u>**Thuật toán**</u>

Giả sử mỗi lần ta rút một tờ tiền, và rút đến khi ≥ m thì dừng lại. Vì thứ tự rút không quan trọng nên ta ưu tiên rút từ trái sang phải. Tức tờ rút sau có thứ tự lớn hơn tờ rút trước.
- Nghiệm x = (x[1], x[2], …), x[i] = j nghĩa là lần chọn thứ i ta chọn tờ tiền thứ j (mệnh giá a[j])
- Tập khả năng: x[i] = j, j = x[i-1]+1 … n.
- Dừng đệ quy: s ≥ m, s = m là nghiệm

<u>**Cài đặt**</u>

```python
def vet(i):
    global s, d
    for j in range(x[i - 1] + 1, n + 1):
        x[i] = j
        s += a[j]
        if s >= m:
            if s == m:
                d += 1
        else:
            vet(i + 1)
        s -= a[j]
```

**Code Python mẫu**

```python
import sys, os

def main():
    if os.path.exists("RUTTIEN3.inp"):
        sys.stdin = open("RUTTIEN3.inp", "r")
        sys.stdout = open("RUTTIEN3.out", "w")
    data = list(map(int, sys.stdin.read().split()))
    m, n = data[0], data[1]
    a = [0] + data[2:2 + n]
    d = 0

    def vet(truoc, s):                 # truoc = chỉ số tờ vừa rút (tờ sau phải có chỉ số lớn hơn)
        nonlocal d
        for j in range(truoc + 1, n + 1):
            s2 = s + a[j]
            if s2 >= m:
                if s2 == m:
                    d += 1
            else:
                vet(j, s2)

    vet(0, 0)
    print(d)

main()
```

n ≤ 50 nên trong trường hợp xấu (nhiều tờ nhỏ, m lớn) quay lui có thể phải xét tới 2⁵⁰ cách — quá chậm. **Cách QHĐ (bổ sung trong bản Python)**, giống bài cái túi: cnt[s] = số cách chọn các tờ có tổng s; xét lần lượt từng tờ, duyệt s **giảm dần** để mỗi tờ chỉ dùng một lần. Độ phức tạp O(n·m).

```python
import sys
data = list(map(int, sys.stdin.read().split()))
m, n = data[0], data[1]
cnt = [1] + [0] * m              # cnt[s] = số cách chọn một số tờ (mỗi tờ tối đa 1 lần) có tổng s
for x in data[2:2 + n]:
    for s in range(m, x - 1, -1):   # duyệt s GIẢM để mỗi tờ chỉ được dùng một lần
        cnt[s] += cnt[s - x]
print(cnt[m])
```

### Bài 58. RUTTIEN4 – Rút tiền 4

Trong máy ATM có **n** tờ tiền có mệnh giá **a₁, a₂, …, aₙ** (đồng). Bạn Nam muốn rút một số tiền là **m** đồng. Cho biết có bao nhiêu cách rút khác nhau có xét đến thứ tự rút.

**Ví dụ**: trong máy có 4 tờ mệnh giá **1, 2, 3, 4** đồng, cần rút ra **6** đồng. Thì cách rút **(1, 2, 3)** (lần đầu rút tờ mệnh giá **1**, lần thứ 2 rút tờ mệnh giá **2** đồng, lần thứ 3 rút tờ mệnh giá **3** đồng) và cách rút **(1, 3, 2)** là hai cách khác nhau.

**Input**:
- Dòng đầu gồm 2 số nguyên **n** và **m (0 < n ≤ 10; 0 < m < 1000)**
- N dòng tiếp theo, dòng thứ **i** là số nguyên dương **a[i] < m.**

**Output**: ghi số nguyên dương **k** là số lượng cách rút.

**Ví dụ**:

| Input | Output |
|---|---|
| 4 6<br>1<br>2<br>3<br>4 | 8 |

**Giải**

https://youtu.be/qwW03xjj5XI

Ta rút lần lượt mỗi lần 1 tờ tiền bất kỳ trong các tờ tiền, giả sử sau k lần (được k tờ) sẽ được số tiền ≥ m thì ta không rút nữa
- Nghiệm: x[1..] với x[i] là chỉ số của tờ tiền mà được rút trong lần i
- Tập khả năng x[i] = j: j ∈ {1, 2, …, n} và free[j] = true, tức tờ j chưa được rút trước đó.
- Điều kiện dừng: tổng số tiền các tờ đã rút ≥ m.

Cài đặt

```python
def vet(i):
    global s, res
    for j in range(1, n + 1):
        if free[j]:
            x[i] = j
            free[j] = False
            s += a[j]
            if s >= m:
                if s == m:
                    res += 1
            else:
                vet(i + 1)
            free[j] = True
            s -= a[j]
```

**Code Python mẫu** (truyền tổng s làm tham số thay cho biến toàn cục)

```python
import sys, os

def main():
    if os.path.exists("RUTTIEN4.inp"):
        sys.stdin = open("RUTTIEN4.inp", "r")
        sys.stdout = open("RUTTIEN4.out", "w")
    data = list(map(int, sys.stdin.read().split()))
    n, m = data[0], data[1]
    a = [0] + data[2:2 + n]
    con = [True] * (n + 1)             # con[j] = True: tờ j chưa bị rút
    d = 0

    def vet(s):
        nonlocal d
        for j in range(1, n + 1):
            if con[j]:
                con[j] = False
                s2 = s + a[j]
                if s2 >= m:
                    if s2 == m:
                        d += 1
                else:
                    vet(s2)
                con[j] = True          # trả tờ j lại để thử khả năng khác

    vet(0)
    print(d)

main()
```

### Bài 59. RUTTIEN5 – Xếp quân hậu

*(Bản gốc chỉ có tên bài, chưa có nội dung.)*

## 3. Chia để trị, tính lũy thừa nhanh

### Bài 60. POWER – Tính lũy thừa

Cho hai số nguyên không âm A và N (A, N ≤ 10¹⁸ và A + N > 0), hãy tính *A^N*.

**Input**:
- Dòng đầu là số nguyên T (T ≤ 10) là số lượng test trong file
- T dòng tiếp theo mỗi dòng gồm 2 số A và N

**Output**: Gồm T dòng, mỗi dòng là kết quả của *A^N* sau khi mod cho (10⁹+9).

**Giới hạn**: 20% điểm có n ≤ 10⁵.

| Input | Output |
|---|---|
| 3<br>3 2<br>9 8<br>1 1000000000 | 9<br>43046721<br>1 |

**Giải**

2. Nghe giảng: https://youtu.be/k_K21UT9W3c

<u>**Cách đơn giản: aⁿ = a\*a\*a…a**</u>

```python
def luythua(a, n):
    s = 1
    for i in range(n):
        s *= a
    return s
```

Độ phức tạp O(N). Để tính aⁿ ta cần n phép tính.

<u>**Chia để trị:**</u>

Tư tưởng của chiến lược chia để trị như sau: Lập công thức tính kết quả bài toán dựa theo bài toán con (cũng bài toán ấy nhưng kích thước nhỏ hơn). Công thức này còn gọi là công thức truy hồi.

ví dụ: aⁿ = a^(n−1) \* a nếu n > 0; aⁿ = 1 nếu n = 0

```
a^5 = a^4                    * a
      (a^3              * a) * a
      ((a^2        * a) * a) * a
      (((a^1  * a) * a) * a) * a
      ((((a^0*a) *a * a) *a) * a
      ((((1*a) *a * a) *a) * a
```

Với các bài toán lập được công thức truy hồi, ta có thể cài đặt <u>**đệ quy**</u> như sau:

```python
def luythua(a, n):
    if n == 0:
        return 1
    return luythua(a, n - 1) * a       # n lớn hơn ~1000 là RecursionError trong Python
```

Với công thức truy hồi trên để tính a¹⁰, hàm ***luythua*** sẽ gọi lại chính nó với các tham số nhỏ hơn

*luythua(a,10) → luythua(a,9) → ... → luythua(a,1) → luythua(a,0)*

ta phải thực hiện n lần gọi hàm lồng nhau, chi phí cũng như cách trên.

<u>**Chia để trị**</u>

Ta xét 1 công thức truy hồi khác cho bài toán trên

```
a^n = a^(n div 2) * a^(n div 2)        nếu n chẵn
      a^(n div 2) * a^(n div 2) * a    nếu n lẻ
      1                                nếu n = 0
```

```python
def lt(a, n):
    if n == 0:
        return 1
    t = lt(a, n // 2)
    t = t * t
    if n % 2 == 0:
        return t
    return t * a
```

Với công thức truy hồi trên để tính a¹⁰, hàm luythua sẽ gọi lại chính như sau:

*luythua(a,10) → luythua(a,5) → luythua(a,2) → luythua(a,1) → luythua(a,0)*

Số lần gọi hàm sẽ ít hơn rất nhiều so với cách trên. Việc "chia" bài toán ra còn phân nửa như trên gọi nôm na là ***"chặt nhị phân"***

<u>**Mod 10⁹+9**</u>

```python
HS = 1000000009
def luythua(a, n):
    if n == 0:
        return 1
    tmp = luythua(a, n // 2)
    tmp = tmp * tmp % HS
    if n % 2 == 0:
        return tmp
    return tmp * (a % HS) % HS
```

**Code Python**

Python có sẵn lũy thừa nhanh: **`pow(a, n, m)`** tính aⁿ mod m trong O(log n) — khi thi dùng luôn hàm này. Code dưới đây viết tay để hiểu cách làm.

```python
import sys, os
M = 1000000009

def lt(a, n):                          # đệ quy chỉ sâu log2(n) <= 60 tầng: an toàn
    if n == 0:
        return 1
    t = lt(a, n // 2)
    t = t * t % M
    if n % 2 == 0:
        return t
    return t * (a % M) % M

def main():
    if os.path.exists("POWER.inp"):
        sys.stdin = open("POWER.inp", "r")
        sys.stdout = open("POWER.out", "w")
    data = list(map(int, sys.stdin.read().split()))
    t = data[0]
    out = []
    for i in range(t):
        a, n = data[1 + 2 * i], data[2 + 2 * i]
        out.append(lt(a, n))           # Python có sẵn: pow(a, n, M) cho cùng kết quả
    print("\n".join(map(str, out)))

main()
```
