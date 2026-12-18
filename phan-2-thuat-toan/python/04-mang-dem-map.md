# IV. MẢNG ĐẾM - MAP

> 🐍 **Bản Python** — đề bài, ví dụ và ý tưởng giải giữ nguyên theo Cẩm nang; code được viết lại bằng Python và đã chạy thử với ví dụ của đề. Code C++/Pascal gốc: [bản C++](../cpp/04-mang-dem-map.md).

> Bản gốc: [thuat_toan_NQV.pdf – trang 28](../thuat_toan_NQV.pdf#page=31)

## 1. Mảng đếm số nguyên

### Bài 21. SONN2 – Số nhỏ nhất 2

Cho **n** số nguyên **a₁, a₂, …, aₙ**. Tìm số nguyên nhỏ nhất chỉ xuất hiện đúng một lần trong dãy.

**Input:**
- Dòng một ghi số nguyên **n (1 ≤ n ≤ 10⁵)**
- Dòng hai ghi n số nguyên **a₁, a₂, …, aₙ. (-10¹⁸ ≤ aᵢ ≤ 10¹⁸)**

**Output:** ghi số tự nhiên nhỏ nhất xuất hiện đúng một lần trong dãy. Nếu không có số nào xuất hiện đúng một lần thì xuất "khong".

**Giới hạn:**
- 25% test có 0 ≤ aᵢ ≤ 3.
- 25% test có 0 ≤ aᵢ ≤ 10⁶.
- 25% test có -10⁶ ≤ aᵢ ≤ 10⁶.
- 25% test không có ràng buộc gì thêm.

**Ví dụ:**

| Input | Output |
|---|---|
| 6<br>1 -3 -5 1 -5 6 | -3 |
| 5<br>1 1 1 5 5 | khong |

**Giải**

https://youtu.be/43k9bwkJboI

đếm số lần xuất hiện của mỗi giá trị

tìm giá trị nhỏ nhất xuất hiện 1 lần

**subtask 1**

```
6
0 0 3 1 2 3
```

dùng 4 biến **d0, d1, d2, d3** để đếm số lần xuất hiện các giá trị 0, 1, 2, 3.

```python
import sys
data = sys.stdin.read().split()
n = int(data[0])
d0 = d1 = d2 = d3 = 0
for x in map(int, data[1:1 + n]):
    if x == 0: d0 += 1
    if x == 1: d1 += 1
    if x == 2: d2 += 1
    if x == 3: d3 += 1
```

**subtask 2, 0 ≤ a[i] ≤ 10⁶**

tính mảng d[], với d[i] = số lần xuất hiện của giá trị i trong dãy số. Trong Python, mảng đếm là list `[0] * (10**6 + 1)`.

```python
import sys
data = sys.stdin.buffer.read().split()
n = int(data[0])
d = [0] * 1000001                     # d[0], d[1], ..., d[1000000]
for x in map(int, data[1:1 + n]):
    d[x] += 1
for i in range(1000001):
    if d[i] == 1:
        print(i)
        break
else:                                 # vòng lặp không gặp break: không có số nào
    print("khong")
```

<u>**sub 3 (-10⁶ ≤ aᵢ ≤ 10⁶.)**</u>

tính d[], d[i + 1000000] sẽ đếm số lần xuất hiện của giá trị i

vd: số lần xuất hiện của giá trị -3, sẽ được d[-3+1000000] đếm

số lần xuất hiện của giá trị -1000000, sẽ được d[-1000000+1000000] (d[0]) đếm

số lần xuất hiện của giá trị 1000000, sẽ được d[1000000+1000000] (d[2 000 000]) đếm

```python
import sys
OFF = 1000000
data = sys.stdin.buffer.read().split()
n = int(data[0])
d = [0] * (2 * OFF + 1)               # d[x + OFF] đếm giá trị x
for x in map(int, data[1:1 + n]):
    d[x + OFF] += 1
for i in range(-OFF, OFF + 1):
    if d[i + OFF] == 1:
        print(i)
        break
else:
    print("khong")
```

<u>**sub 4**</u> **(-10⁹ ≤ aᵢ ≤ 10⁹)**

**dict** (hoặc `collections.Counter`) gần giống như mảng 1 chiều, nhưng khóa có thể âm, lớn tùy ý, không cần liên tiếp — tương đương `map` của C++. Khác `map` của C++: dict **không** tự sắp xếp theo khóa, nên muốn tìm giá trị nhỏ nhất thì dùng `min(...)` hoặc `sorted(...)`.

```
7
1 -3 -5 1 -5 6 1000000000
d[]    2     1     2     1     1
      -5    -3     1     6     1000000000
```

**Code Python**

```python
import sys, os
from collections import Counter

def main():
    if os.path.exists("b.inp"):
        sys.stdin = open("b.inp", "r")
        sys.stdout = open("b.out", "w")
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = list(map(int, data[1:1 + n]))
    d = Counter(a)                    # d[x] = số lần xuất hiện của x (khóa âm, lớn tùy ý)

    ung_vien = [x for x, c in d.items() if c == 1]
    print(min(ung_vien) if ung_vien else "khong")

main()
```

## 2. Mảng đếm ký tự

### Bài 22. CHUCAI – Đếm chữ cái

Nhập xâu S, xuất ra số lần xuất hiện các chữ cái tiếng anh viết hoa trong S.

**Input:** xâu s dài không quá 255 kí tự

**Output:** số lượng các kí tự, mỗi kí tự và số lượng xuất trên một dòng, theo thứ tự A – Z.

| Input | Output |
|---|---|
| AABCAEEF12AbA | A 5<br>B 1<br>C 1<br>E 2<br>F 1 |

**Giải, video pc**

https://youtu.be/6KfHgQlvykY

Mỗi ký tự có 1 mã số cố định, gọi là mã ASCII

các ký tự 'A' … 'Z' có mã ascii tương ứng 65 … 90

dùng một mảng d[100] để đếm số lần xuất hiện một kí tự (Python: `ord(c)` lấy mã ASCII, `chr(i)` đổi ngược lại).

d[i] = số lần xuất hiện của ký tự có mã ASCII là i.

Ví dụ: d[65] đếm số chữ 'A', d[66] đếm số chữ 'B', …, d[90] đếm chữ 'Z'

Duyệt các kí tự của ***s***, nếu gặp kí tự là chữ cái viết hoa thì cập nhật phần tử trong d[] tương ứng.

Sau khi cập nhật d[], ta duyệt các ký tự 'A'... 'Z' và xuất ra các kí tự có d[] > 0

Cách ngắn bằng `Counter`:

```python
from collections import Counter
s = input()
d = Counter(c for c in s if c.isupper())
for c in sorted(d):
    print(c, d[c])
```

**Code Python mẫu**

```python
s = input()
d = [0] * 100                         # d[i] đếm ký tự có mã ASCII i
for c in s:
    if "A" <= c <= "Z":
        d[ord(c)] += 1
for i in range(ord("A"), ord("Z") + 1):
    if d[i] > 0:
        print(chr(i), d[i])
```

