# IX. SORT – TÌM KIẾM NHỊ PHÂN

> 🐍 **Bản Python** — đề bài, ví dụ và ý tưởng giải giữ nguyên theo Cẩm nang; code được viết lại bằng Python và đã chạy thử với ví dụ của đề. Code C++/Pascal gốc: [bản C++](../cpp/09-sap-xep-tim-kiem-nhi-phan.md).

> Bản gốc: [thuat_toan_NQV.pdf – trang 70](../thuat_toan_NQV.pdf#page=73)

## 1. Sort tăng

> **Công dụng**: giúp sắp xếp 1 dãy phần tử (số, xâu) theo thứ tự tăng dần.
> **Tốc độ**: Nlog(N), sắp xếp được dãy 10⁶ phần tử
> **Ý tưởng**: dùng `list.sort()` hoặc `sorted()` trong Python

### Bài 45. SORTTANG – Sắp xếp tăng

Cho 1 dãy **N** số nguyên **a₁, a₂, …, a_N** và số nguyên dương **K.**

**Yêu cầu**: Sắp xếp dãy số tăng dần (phần tử sau ≥ phần tử trước) và cho biết giá trị phần tử thứ **K** của dãy sau khi sắp xếp.

**Input**
- Dòng đầu ghi 2 số nguyên dương **N** và **K (N ≤ 10⁶; 1 ≤ K ≤ N)**
- Dòng thứ hai ghi **N** số nguyên **a₁, a₂, …, a_N (|aᵢ| ≤ 10⁹)**

**Output:** Ghi giá trị của phần tử thứ **K** trong dãy sau khi sắp xếp

**Giới hạn:**
- 50% test có **N <= 1000**
- 50% test không ràng buộc gì thêm

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 11 4<br>6 -2 3 -1 4 -1 3 -1 0 5 4 | -1 | Dãy sau khi sắp xếp<br>-2 -1 -1 <u>**-1**</u> 0 3 3 4 4 5 6 |

**Giải**

video sorttang c https://youtu.be/5p9dPB0sB68

Dùng **a.sort()** để sắp xếp list a tăng dần tại chỗ, hoặc **sorted(a)** để tạo list mới đã sắp xếp.

List Python đánh số từ 0 nên phần tử thứ K là **a[K − 1]**.

Muốn sắp xếp một đoạn a[l..r]: `a[l:r + 1] = sorted(a[l:r + 1])`.

**Code Python**

```python
import sys
data = sys.stdin.buffer.read().split()
n, k = int(data[0]), int(data[1])
a = sorted(map(int, data[2:2 + n]))      # sắp xếp tăng dần
print(a[k - 1])                          # list Python đánh số từ 0
```

## 2. Sort giảm

> **Công dụng**: giúp sắp xếp 1 dãy phần tử (số, xâu) theo thứ tự giảm dần.
> **Tốc độ**: Nlog(N), sắp xếp được dãy 10⁶ phần tử
> **Ý tưởng**: dùng `sorted(..., reverse=True)` trong Python

### Bài 46. SORTGIAM – Sắp xếp giảm

Cho 1 dãy **N** số nguyên **a₁, a₂, …, a_N** và số nguyên dương **K.**

Yêu cầu: **Sắp xếp dãy số giảm dần (phần tử sau ≤ phần tử trước) và cho biết giá trị phần tử thứ K của dãy**

**Input**
- Dòng đầu ghi 2 số nguyên dương n và k (n ≤ 10⁶; 1 ≤ K ≤ N)
- Dòng thứ hai ghi n số nguyên a1, a2, …, an (|aᵢ| ≤ 10⁹)

**Output:** Ghi giá trị của phần tử thứ K trong dãy sau khi sắp xếp

**Giới hạn:**
- 75% test có n ≤ 10³
- 25% test có n ≤ 10⁶.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 11 4<br>6 -2 3 -1 4 -1 3 -1 0 5 4 | 4 | Dãy sau khi sắp xếp<br>6 5 4 <u>**4**</u> 3 3 0 -1 -1 -1 -2 |

**giải**

video sortgiam c https://youtu.be/J3xxfKJH8D0

sub 1

dùng thuật toán nổi bọt, bubble sort

sub 2

dùng thuật toán quicksort

dùng hàm `sorted()` với `reverse=True` (hoặc `key=lambda x: -x`)

**Code Python**

```python
import sys
data = sys.stdin.buffer.read().split()
n, k = int(data[0]), int(data[1])
a = sorted(map(int, data[2:2 + n]), reverse=True)   # giảm dần
print(a[k - 1])
```

## 3. Sort theo khóa

### Bài 47. CHON – Chọn đội tuyển

Trường THPT XYZ cần chọn 3 học sinh để lập đội tuyển tham dự kỳ thi Tin học trẻ tỉnh Đồng Nai năm 2013. Cho một danh sách gồm **n** học sinh, mỗi học sinh có các thông tin sau:
- Số thứ tự.
- Họ tên: là một xâu kí tự độ dài không quá **30**.
- Điểm toán, điểm tin: là số nguyên trong đoạn từ **0** đến **10.**

Các học sinh được đánh giá theo các tiêu chí như sau:
- Chọn các học sinh có tổng (điểm toán + điểm tin) cao nhất.
- Nếu có nhiều học sinh có tổng (điểm toán + điểm tin) bằng nhau, thì chọn học sinh có điểm tin cao hơn.
- Nếu có nhiều học sinh có tổng (điểm toán + điểm tin) bằng nhau và có điểm tin bằng nhau, thì chọn học sinh có số thứ tự nhỏ hơn.

**Yêu cầu**: Hãy chọn ra 3 học sinh giỏi nhất, giỏi nhì, giỏi ba trong **n** học sinh để lập đội tuyển.

**Input**:
- Dòng đầu tiên là số **n (3 ≤ n ≤ 10⁶).**
- N nhóm dòng sau là thông tin của n học sinh theo số thứ tự từ 1 đến n. Thông tin mỗi học sinh ghi trên 2 dòng
  - Dòng 1: họ tên
  - Dòng 2: điểm toán và điểm tin cách nhau một khoảng trắng.

**Output**: ghi thông tin 3 học sinh được chọn theo thứ tự giỏi nhất, giỏi nhì, giỏi ba. Mỗi thông tin của học sinh được mô tả trên 2 dòng:
- Dòng 1: số thứ tự của học sinh đó
- Dòng 2: họ tên của học sinh đó.

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 4<br>Nguyen Van A<br>6 7<br>Tran Thi B<br>5 8<br>Lam Tam C<br>5 9<br>Trieu D<br>6 7 | 3<br>Lam Tam C<br>2<br>Tran Thi B<br>1<br>Nguyen Van A | học sinh Lam Tam C (có số thứ tự là 3) có tổng (điểm Toán + điểm Tin) = 14 cao nhất trong các học sinh nên là học sinh giỏi nhất. 3 học sinh còn lại đều có tổng (điểm Toán + điểm Tin) = 13, nhưng học sinh Trần Thị B (số thứ tự 2) có điểm Tin = 8 cao nhất nên là học sinh giỏi thứ nhì, hai học sinh còn lại có cùng điểm Tin = 7, ta chọn học sinh Nguyen Van A vì có số thứ tự bằng 1 nhỏ hơn số thự tự của học sinh Trieu D (có số thứ tự bằng 4) |

**giải**

Cách 1 https://youtu.be/muIQl0nzjG8

Cách 2 https://youtu.be/Ff4KxrtSBv0

**Tuple (bộ giá trị)**: dùng để lưu giá trị của đối tượng có nhiều thông tin — tương đương `struct` của C++. Muốn đặt tên cho từng trường thì dùng class (xem Phần 1 – Bài 4), nhưng khi thi tuple là đủ và nhanh nhất.

Mỗi học sinh lưu thành một tuple

```python
# Python không cần khai báo struct: mỗi học sinh là một tuple (họ tên, điểm toán, điểm tin, stt)
hs = ("Nguyen Van A", 6, 7, 1)
ht, to, ti, stt = hs                     # "mở" tuple ra các biến
print(ht, to + ti)
```

![biến hs x](../hinh/chon-struct.png)

```python
import sys
lines = sys.stdin.read().splitlines()   # đọc theo dòng vì họ tên có dấu cách
n = int(lines[0])
a = []
for i in range(1, n + 1):
    ht = lines[2 * i - 1]
    to, ti = map(int, lines[2 * i].split())
    a.append((ht, to, ti, i))
```

**Thuật toán 1**: sort các học sinh theo độ ưu tiên (tốt) giảm dần, lấy 3 học sinh đầu tiên.

Trong Python **không** viết hàm so sánh hai học sinh như C++. Thay vào đó viết hàm **khóa** `key`: biến mỗi học sinh thành một tuple sao cho **tuple nhỏ hơn = học sinh được ưu tiên hơn**. Tiêu chí "càng lớn càng tốt" thì đổi dấu.

```python
def khoa(x):
    ht, to, ti, stt = x
    # tổng giảm dần, điểm tin giảm dần, stt tăng dần -> đổi dấu các tiêu chí "giảm dần"
    return (-(to + ti), -ti, stt)
```

**Code Python mẫu**

Để code nhanh hơn, đặt luôn khóa vào đầu tuple rồi `sort()` không cần `key`. (Chỉ cần 3 học sinh đầu nên có thể dùng `heapq.nsmallest(3, a)` — O(n), không phải sắp xếp cả 10⁶ phần tử.)

```python
import sys, os

def main():
    if os.path.exists("CHON.inp"):
        sys.stdin = open("CHON.inp", "r")
        sys.stdout = open("CHON.out", "w")
    lines = sys.stdin.read().splitlines()
    n = int(lines[0])
    a = []
    for i in range(1, n + 1):
        to, ti = map(int, lines[2 * i].split())
        a.append((-(to + ti), -ti, i, lines[2 * i - 1]))   # khóa đặt trước, họ tên cuối
    a.sort()                               # tuple so sánh lần lượt từng thành phần
    out = []
    for _, _, stt, ht in a[:3]:
        out.append(str(stt))
        out.append(ht)
    print("\n".join(out))

main()
```

## 4. Tìm kiếm nhị phân trên dãy phần tử đã sắp xếp

> **Công dụng**: tìm nhanh phần tử trong 1 dãy đã sắp xếp thỏa điều kiện nào đó.
> **Chi phí**: log(N)

### Bài 48. XUATHIEN – Xuất hiện

Cho dãy **a** có **m** số nguyên **a₁, a₂, …, aₘ**. Dãy **b** có **n** số nguyên **b₁, b₂, …, bₙ**. Cho biết có bao nhiêu phần tử trong dãy **a** có xuất hiện trong dãy **b**.

**Input**
- Dòng đầu gồm 2 số **m, n (0 < m, n ≤ 10⁵)**
- **m** dòng tiếp theo, dòng thứ **i** là số nguyên **aᵢ (|aᵢ| ≤ 10⁹)**
- **n** dòng tiếp theo, dòng thứ **i** là số nguyên **bᵢ (|bᵢ| ≤ 10⁹; b₁ ≤ b₂ ≤ ... ≤ bₙ)**

**Output**: Số lượng phần tử trong dãy **a** xuất hiện trong **b.**

**Giới hạn**: 75% test có **m, n ≤ 10³.**

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 3 5<br>1<br>2<br>3<br>1<br>3<br>3<br>4<br>5 | 2 | các số nguyên 1, 3 của dãy a có xuất hiện trong dãy b. |

**Giải sort, bs**

https://www.youtube.com/watch?v=DAlcjsT5F1E (phút 16 trở đi)

sub 1: (tìm kiếm tuần tự)

lấy từng phần tử a[i] trong dãy a,

&nbsp;&nbsp;&nbsp;&nbsp;dùng tìm kiếm tuần tự để kiểm tra có xuất hiện trong b hay không?

```python
res = 0
for i in range(m):
    d = 0
    for j in range(n):
        if b[j] == a[i]:
            d += 1
    if d > 0:
        res += 1
```

<u>**sub 2: (tìm kiếm nhị phân)**</u>

<u>**Thuật toán**</u>

Sort b[] không giảm.

Duyệt a[], thực hiện tìm kiếm nhị phân từng phần tử a[i] trên mảng b[]

<u>**Cài đặt**</u>

![mảng b đã sắp xếp](../hinh/xuathien-bs.png)

a[i] = 5

Ta viết hàm ***search(x)*** để tìm trên b[] có phần tử nào bằng x không?

```python
def search(x):
    l, r = 0, n - 1
    while l <= r:
        m = (l + r) // 2
        if b[m] == x:
            return True
        if b[m] < x:
            l = m + 1
        else:
            r = m - 1
    return False
```

**Code Python mẫu, không đệ quy**

```python
import sys, os

def bs(b, x):                     # tìm kiếm nhị phân x trên b đã sắp xếp
    l, r = 0, len(b) - 1
    while l <= r:
        m = (l + r) // 2
        if b[m] == x:
            return True
        if b[m] < x:
            l = m + 1
        else:
            r = m - 1
    return False

def main():
    if os.path.exists("xuathien.inp"):
        sys.stdin = open("xuathien.inp", "r")
        sys.stdout = open("xuathien.out", "w")
    data = sys.stdin.buffer.read().split()
    m, n = int(data[0]), int(data[1])
    a = list(map(int, data[2:2 + m]))
    b = sorted(map(int, data[2 + m:2 + m + n]))
    d = 0
    for x in a:
        if bs(b, x):
            d += 1
    print(d)

main()
```

**Giải 2, dùng thư viện bisect** (tương đương lower_bound, upper_bound của C++)

`bisect_left(b, x)` → chỉ số của phần tử đầu tiên ≥ x (bằng `len(b)` nếu không có)

`bisect_right(b, x)` → chỉ số của phần tử đầu tiên > x

Số phần tử bằng x: `bisect_right(b, x) - bisect_left(b, x)`

**Code Python mẫu**

```python
import sys, os
from bisect import bisect_left

def main():
    if os.path.exists("xuathien.inp"):
        sys.stdin = open("xuathien.inp", "r")
        sys.stdout = open("xuathien.out", "w")
    data = sys.stdin.buffer.read().split()
    m, n = int(data[0]), int(data[1])
    a = list(map(int, data[2:2 + m]))
    b = sorted(map(int, data[2 + m:2 + m + n]))
    d = 0
    for x in a:
        j = bisect_left(b, x)             # chỉ số phần tử đầu tiên >= x
        if j < n and b[j] == x:           # kiểm tra j < n: x có thể lớn hơn mọi phần tử
            d += 1
    print(d)
    # Chỉ cần biết "có xuất hiện hay không" thì dùng set còn gọn hơn:
    # s = set(b); print(sum(1 for x in a if x in s))

main()
```

