# VI. BẢNG CON

> 🐍 **Bản Python** — đề bài, ví dụ và ý tưởng giải giữ nguyên theo Cẩm nang; code được viết lại bằng Python và đã chạy thử với ví dụ của đề. Code C++/Pascal gốc: [bản C++](../cpp/06-bang-con.md).

> Bản gốc: [thuat_toan_NQV.pdf – trang 42](../thuat_toan_NQV.pdf#page=45)

## 1. Tổng bảng con

### Bài 28. TONGBANGCON – Tính tổng bảng con

Cho bảng A gồm **m x n** số nguyên và **k** truy vấn. Mỗi truy vấn dạng **x[1] y[1] x[2] y[2] (x[1] ≤ x[2]; y[1] ≤ y[2]).**

**Yêu cầu**: với mỗi truy vấn, hãy tính tổng các số nguyên trong bảng con có góc trái trên là **x[1] y[1]** và góc phải dưới là **x[2] y[2].**

**Input**
- Dòng đầu ghi 2 số nguyên dương **m n. (1 ≤ m, n ≤ 1000)**
- **m** dòng sau, mỗi dòng ghi **n** số nguyên của bảng **a. (a[i] ≤ 10¹²)**
- Dòng tiếp theo ghi số nguyên dương **k (1 ≤ k ≤ 10⁵)**
- k dòng tiếp theo, mỗi dòng ghi bốn số nguyên **x[1] y[1] x[2] y[2] (1 ≤ x[1] ≤ x[2] ≤ m; 1 ≤ y[1] ≤ y[2] ≤ n)**

**Output:** xuất **k** dòng, mỗi dòng là đáp án của một truy vấn.

**Giới hạn:**
- 75% test có **m, n, k ≤ 500**
- 25% test không có ràng buộc thêm

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 4 6<br>1 9 1 1 4 1<br>9 9 9 9 3 2<br>1 9 9 9 2 3<br>1 9 9 1 1 4<br>3<br>1 1 2 2<br>2 1 3 4<br>3 5 4 5 | 28<br>64<br>3 | 3 bảng con cần tính tổng như sau:<br>![3 bảng con](../hinh/tongbangcon-vidu.png) |

**giải**

https://youtu.be/4fWYg3rpBUk

**subtask 1**

```python
def tong(x1, y1, x2, y2):
    s = 0
    for i in range(x1, x2 + 1):
        s += sum(a[i][y1:y2 + 1])       # cộng cả đoạn hàng bằng sum: nhanh hơn 2 vòng for
    return s

def giai():
    k = int(input())
    for _ in range(k):
        x1, y1, x2, y2 = map(int, input().split())
        print(tong(x1, y1, x2, y2))
```

**subtask 2**

tạo trước mảng f[][] với f[i][j] = tổng bảng con có góc trái trên (1, 1) và góc phải dưới (i, j)

(Bảng 1000×1000 là 10⁶ ô: hai vòng `for` lồng nhau trong Python mất khoảng 1 giây. Code đầy đủ bên dưới tính theo từng hàng: f[i][j] = f[i−1][j] + (a[i][1] + … + a[i][j]), dùng `accumulate` và list comprehension → nhanh hơn vài lần.)

```python
def tinhf():
    for i in range(1, m + 1):
        for j in range(1, n + 1):
            f[i][j] = f[i - 1][j] + f[i][j - 1] - f[i - 1][j - 1] + a[i][j]
```

![Ví dụ tính f[3,5] và tong(2,3,3,5)](../hinh/tongbangcon-f.png)

```python
def tong(x1, y1, x2, y2):
    return f[x2][y2] - f[x1 - 1][y2] - f[x2][y1 - 1] + f[x1 - 1][y1 - 1]
```

**Code Python**

```python
import sys
from itertools import accumulate

def main():
    data = sys.stdin.buffer.read().split()
    pos = 0
    m, n = int(data[0]), int(data[1]); pos = 2
    # f[i][j] = tổng bảng con (1,1)-(i,j); hàng 0 và cột 0 bằng 0
    f = [[0] * (n + 1)]
    for i in range(1, m + 1):
        row = accumulate(map(int, data[pos:pos + n])); pos += n     # tiền tố của hàng i
        # f[i][j] = f[i-1][j] + (a[i][1] + ... + a[i][j])
        f.append([0] + [x + y for x, y in zip(f[i - 1][1:], row)])
    k = int(data[pos]); pos += 1
    out = []
    for _ in range(k):
        x1, y1, x2, y2 = map(int, data[pos:pos + 4]); pos += 4
        out.append(f[x2][y2] - f[x1 - 1][y2] - f[x2][y1 - 1] + f[x1 - 1][y1 - 1])
    sys.stdout.write("\n".join(map(str, out)) + "\n")

main()
```

## 2. Tăng bảng con

### Bài 29. TANGBANG – Tăng bảng

Cho bảng **C** gồm **M \* N** số nguyên, ban đầu có giá trị **0**. Ta thực hiện **Q** truy vấn, mỗi truy vấn có dạng **a₁ b₁ a₂ b₂** sẽ tăng các phần tử trong bảng con có góc trái trên **(a₁, b₁)**, góc phải dưới **(a₂, b₂)** lên 1 đơn vị.

**Yêu cầu**: tìm giá trị lớn nhất có trong bảng.

**Input**
- Dòng đầu ghi 3 số nguyên dương **M, N, Q (1 ≤ M, N, Q ≤ 10³)**
- **Q** dòng tiếp theo, mỗi dòng ghi bốn số **a₁ b₁ a₂ b₂** mô tả một truy vấn **(1 ≤ a₁ ≤ a₂ ≤ M; 1 ≤ b₁ ≤ b₂ ≤ N)**

**Output:** Ghi giá trị lớn nhất của bảng.

**Giới hạn:**
- 75% test có **1 ≤ M, N, Q ≤ 100**
- 25% test không có giới hạn thêm.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 3 4 2<br>1 2 3 3<br>2 1 3 4 | 2 | Giá trị của bảng sau truy vấn 1:<br>0 1 1 0<br>0 1 1 0<br>0 1 1 0<br>Giá trị của bảng sau truy vấn 2:<br>0 1 1 0<br>1 2 2 1<br>1 2 2 1 |

**giải**

tính các phần tử của bảng sau Q truy vấn, rồi maxx

**sub 1**

với mỗi truy vấn

&nbsp;&nbsp;&nbsp;&nbsp;duyệt qua từng phần tử của bảng con a1 b1 a2 b2

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;tăng mỗi phần tử lên 1

tìm giá trị maxx của bảng

**sub 2**

![bảng con](../hinh/tangbang-sub2.png)

với mỗi truy vấn, ta cập nhật

```python
c[a1][b1] += 1
c[a1][b2 + 1] -= 1
c[a2 + 1][b1] -= 1
c[a2 + 1][b2 + 1] += 1
```

sau đó duyệt qua bảng c[] [] để cập nhật giá trị cho mỗi phần tử:

```python
for i in range(1, m + 1):
    for j in range(1, n + 1):
        c[i][j] += c[i - 1][j] + c[i][j - 1] - c[i - 1][j - 1]
```

tìm giá trị maxx của bảng.

**Code Python**

```python
import sys
from itertools import accumulate

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    m, n, q = data[0], data[1], data[2]
    c = [[0] * (n + 2) for _ in range(m + 2)]
    for t in range(q):
        a1, b1, a2, b2 = data[3 + 4 * t:7 + 4 * t]
        c[a1][b1] += 1
        c[a1][b2 + 1] -= 1
        c[a2 + 1][b1] -= 1
        c[a2 + 1][b2 + 1] += 1
    maxx = 0
    prev = [0] * (n + 2)
    for i in range(1, m + 1):
        # tiền tố 2 chiều: cur[j] = prev[j] + (c[i][1] + ... + c[i][j])
        cur = [x + y for x, y in zip(prev, accumulate(c[i]))]
        maxx = max(maxx, max(cur[1:n + 1]))
        prev = cur
    print(maxx)

main()
```

## 3. Bảng hình thoi

### Bài 30. BHTHOI – Bảng hình thoi

Cho bảng số nguyên **n x n**. Cho **m** truy vấn, mỗi truy vấn gồm ba số **x y k,** yêu cầu tính tổng bảng con **hình thoi vuông** có tâm là ô **(x, y)** và đường chéo **2\*k + 1** (tính tổng các phần tử cách ô **(x, y)** không quá **k** theo khoảng cách Mahatan, **|x₁ – x| + |y₁ – y| ≤ k)**

**Input:**
- Dòng đầu ghi số nguyên dương **n (1 ≤ n ≤ 500)**
- **n** dòng sau, mỗi dòng ghi n số nguyên **aᵢ,ⱼ (|aᵢ,ⱼ| ≤ 10⁹)**
- dòng tiếp theo ghi số nguyên dương m là số lượng truy vấn **(1 ≤ m ≤ 10⁵)**
- **m** dòng tiếp theo, mỗi dòng ghi ba số nguyên dương **x y k** thể hiện một truy vấn **(1 ≤ x, y, k ≤ n).** Dữ liệu đảm bảo toàn bộ bảng hình thoi nằm trong bảng lớn.

**Output**: ghi m dòng, mỗi dòng là kết quả một truy vấn.

**Giới hạn:**
- 75% test có **m, k ≤ 100**
- 25% test không có giới hạn gì thêm

**Ví dụ:** (các số in đậm là hình thoi tâm (3, 3), k = 2)

| Input | Output |
|---|---|
| 5<br>2 2 **1** 4 5<br>4 **1 1 1** 9<br>**1 1 <u>1</u> 1 1**<br>2 **1 1 1** 5<br>6 7 **1** 9 2<br>3<br>3 3 2<br>2 2 1<br>2 3 1 | 13<br>9<br>5 |

**Giải, sub1**

```python
for _ in range(m):
    x, y, k = map(int, input().split())
    s = 0
    for i in range(x - k, x + k + 1):
        for j in range(y - k, y + k + 1):
            if abs(i - x) + abs(j - y) <= k:
                s += a[i][j]
    print(s)
```

**giải, sub2**

https://youtu.be/_S8FgeWN8TE

chuyển bảng a[][] sang bảng b[][] theo quy tắc

với mỗi ô (x, y) bên bảng a, sẽ tương ứng với ô (u, v) bên bảng b theo công thức
- u = x – y + n
- v = x + y

ví dụ: x = 1, y = 1
- u = n
- v = 2

![Bảng a và bảng b sau khi xoay 45°](../hinh/bhthoi-xoay.png)

**Code Python**

```python
import sys
from itertools import accumulate

def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    pos = 1
    N2 = 2 * n
    b = [[0] * (N2 + 1) for _ in range(N2 + 1)]
    for i in range(1, n + 1):
        for j in range(1, n + 1):
            b[i - j + n][i + j] = int(data[pos]); pos += 1      # xoay 45°: (i, j) -> (u, v)
    f = [[0] * (N2 + 1)]
    for u in range(1, N2 + 1):
        f.append([x + y for x, y in zip(f[u - 1], accumulate(b[u]))])

    m = int(data[pos]); pos += 1
    out = []
    for _ in range(m):
        x, y, k = int(data[pos]), int(data[pos + 1]), int(data[pos + 2]); pos += 3
        u, v = x - y + n, x + y
        u1, v1, u2, v2 = u - k, v - k, u + k, v + k
        out.append(f[u2][v2] - f[u1 - 1][v2] - f[u2][v1 - 1] + f[u1 - 1][v1 - 1])
    sys.stdout.write("\n".join(map(str, out)) + "\n")

main()
```
