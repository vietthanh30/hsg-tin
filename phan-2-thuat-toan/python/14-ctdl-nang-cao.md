# XIV. CTDL NÂNG CAO

> 🐍 **Bản Python** — đề bài, ví dụ và ý tưởng giải giữ nguyên theo Cẩm nang; code được viết lại bằng Python và đã chạy thử với ví dụ của đề. Code C++/Pascal gốc: [bản C++](../cpp/14-ctdl-nang-cao.md).

> Bản gốc: [thuat_toan_NQV.pdf – trang 118](../thuat_toan_NQV.pdf#page=121)

## 1. Heap, Priority queue

### Bài 64. QBHEAP – Hàng đợi có độ ưu tiên

Cho trước một danh sách rỗng. Người ta xét hai thao tác trên danh sách đó:
- Thao tác **"+V"** (ở đây **V** là một số tự nhiên **<= 10⁹**): Nếu danh sách đang có ít hơn **15000** phần tử thì thao tác này bổ sung thêm phần tử **V** vào danh sách; Nếu không, thao tác này không có hiệu lực.
- Thao tác "-": Nếu danh sách đang không rỗng thì thao tác này loại bỏ tất cả các phần tử lớn nhất của danh sách; Nếu không, thao tác này không có hiệu lực.

**Yêu cầu**: Liệt kê những giá trị khác nhau có trong danh sách theo thứ tự giảm dần sau khi thực hiện dãy thao tác.

**Input**: Gồm nhiều dòng, mỗi dòng ghi một thao tác. Thứ tự các thao tác trên các dòng được liệt kê theo đúng thứ tự sẽ thực hiện. Có không quá **5\*10⁴** dòng.

**Output**
- Dòng 1: Ghi số lượng những giá trị khác nhau còn lại trong danh sách.
- Các dòng tiếp theo: Liệt kê những giá trị khác nhau đó theo thứ tự giảm dần, mỗi dòng 1 số.

**Ví dụ:**

| Input | Output |
|---|---|
| +1<br>+3<br>+2<br>+3<br>-<br>+4<br>+4<br>-<br>+2<br>+9<br>+7<br>+8<br>- | 4<br>8<br>7<br>2<br>1 |

**giải**

https://youtu.be/VBFTCWo2J7o

**Heap** (**Priority Queue**) là cấu trúc dữ liệu lưu trữ 1 tập hợp các phần tử và cho phép lấy ra phần tử lớn nhất (hoặc nhỏ nhất) một cách nhanh chóng.

Python dùng thư viện **`heapq`** trên một list: `heappush(h, x)` thêm, `heappop(h)` lấy ra, `h[0]` là phần tử **nhỏ nhất** — mỗi thao tác O(log n). Ngược với `priority_queue` của C++ (mặc định lớn nhất), muốn heap **lớn nhất** thì lưu số đối `-x`.

https://vnoi.info/wiki/translate/wcipeg/Binary-Heap

```python
import heapq

a = []                                 # heapq là heap NHỎ NHẤT -> lưu số đối để lấy lớn nhất

def xuli(s):
    if s[0] == "+":
        if len(a) >= 15000:
            return
        heapq.heappush(a, -int(s[1:]))
    elif a:
        num = a[0]                     # phần tử lớn nhất (dạng số đối)
        while a and a[0] == num:
            heapq.heappop(a)

def xuat():
    res = []
    while a:
        res.append(-a[0])
        num = a[0]
        while a and a[0] == num:
            heapq.heappop(a)
    print(len(res))
    for x in res:
        print(x)
```

Cài đặt Heap min — với `heapq` thì không cần làm gì thêm:

```python
import heapq
hmin = []
for x in (5, 1, 8):
    heapq.heappush(hmin, x)
print(hmin[0])                         # 1: heapq mặc định đã là heap min
print(heapq.heappop(hmin))             # lấy ra phần tử nhỏ nhất
```

**Code Python mẫu**

```python
import sys, os
import heapq

def main():
    if os.path.exists("QBHEAP.inp"):
        sys.stdin = open("QBHEAP.inp", "r")
        sys.stdout = open("QBHEAP.out", "w")
    a = []                             # lưu -V để heap min đóng vai heap max
    for s in sys.stdin.read().split():
        if s[0] == "+":
            if len(a) < 15000:
                heapq.heappush(a, -int(s[1:]))
        elif a:
            num = a[0]
            while a and a[0] == num:   # xóa TẤT CẢ phần tử lớn nhất
                heapq.heappop(a)
    res = sorted(set(-x for x in a), reverse=True)   # các giá trị khác nhau, giảm dần
    print(len(res))
    if res:
        print("\n".join(map(str, res)))

main()
```

## 2. Segment tree

### Bài 65. QUERY – Truy vấn

Hệ thống quản lý nhân sự của công ty X cần quản lý thông tin về lương của **n** nhân viên dánh số từ **1** tới **n**. Lương khởi điểm của tất cả các nhân viên là **0** và hệ thống cần cung cấp hai lệnh:
- Lệnh cập nhật **S**(i, k): Đặt lương cho nhân viên **i** là **k (1 ≤ i ≤ n; 0 ≤ k ≤ 10⁹)**
- Lệnh truy vấn **Q**(i, j): Cho biết lương của nhân viên hưởng lương cao nhất trong số các nhân viên từ **i** tới **j (i ≤ i ≤ j ≤ n)**

**Yêu cầu:** Cho một dãy **m** lệnh thuộc một trong hai loại trên, hãy trả lời tất cả các lệnh truy vấn

**Input**
- Dòng 1 chứa hai số nguyên dương **n, m** ≤ 10⁵.
- **m** dòng tiếp theo, mỗi dòng chứa thông tin về một lệnh, đầu tiên là một ký tự thuộc **{S; Q}**
  - Nếu ký tự đầu dòng là **S**, tiếp theo là hai số nguyên **i, k** cho biết lệnh đó là **S**(i, k)
  - Nếu ký tự đầu dòng là Q, tiếp theo là hai số nguyên **i, j** cho biết lệnh đó là **Q**(i, j)

**Output** : Tuong ứng với mỗi lệnh truy vấn **Q** trong file dữ liệu, ghi ra trên một dòng một số nguyên là câu trả lời cho truy vấn đó.

**Subtask**
- 80% test có **m, n ≤ 10³.**
- 20% test có **m, n ≤ 10⁵.**

**Ví dụ**

| Input | Output | |
|---|---|---|
| 5 6<br>S 2 1<br>S 4 5<br>Q 2 4<br>S 3 6<br>S 2 7<br>Q 1 4 | 5<br>7 | 0 0 0 0 0<br>0 1 0 0 0<br>0 1 0 5 0<br>5<br>0 1 6 5 0<br>0 7 6 5 0<br>7 |

**giải**

video query sub1 c https://youtu.be/XhiAeoamziU

video query sub2 c https://youtu.be/L6pQzxjKVRo

Segment Tree là một cấu trúc dữ liệu được sử dụng rất nhiều trong các kỳ thi, đặc biệt là trong những bài toán xử lý đoạn con phần tử của dãy

Segment Tree là một cây có đặc điểm mỗi nút là lá hoặc có đúng 2 nút con, với mỗi nút quản lý một đoạn trên dãy số.

Với một dãy số gồm N phần tử, nút gốc sẽ lưu thông tin về đoạn [1, N], nút con trái của nó sẽ lưu thông tin về đoạn [1, N/2] và nút con phải sẽ lưu thông tin về đoạn [N/2+1,N]. Tổng quát hơn: nếu nút A lưu thông tin đoạn [i, j], thì 2 con của nó: A₁ và A₂ và sẽ lưu thông tin của các đoạn [i, (i + j)/2] và đoạn [(i+j)/2+1, j]

**Ví dụ:** Xét một dãy gồm 7 phần tử, Segment Tree sẽ quản lý các đoạn như sau:

![segment tree 7 phần tử](../hinh/segment-tree.png)

**Cài đặt**

Để cài đặt, ta có thể dùng một mảng 1 chiều, phần tử thứ nhất của mảng thể hiện nút gốc. Phần tử thứ id sẽ có 2 con là 2\*id (con trái) và 2\*id+1 (con phải). Với cách cài đặt này, người ta đã chứng minh được bộ nhớ cần dùng cho ST không quá 4\*n phần tử.

**Code Python** (đệ quy, giống cách cài đặt trên)

```python
import sys, os

def main():
    if os.path.exists("a.inp"):
        sys.stdin = open("a.inp", "r")
        sys.stdout = open("a.out", "w")
    data = sys.stdin.buffer.read().split()
    n, m = int(data[0]), int(data[1])
    ST = [0] * (4 * n + 5)

    def update(id, l, r, i, v):        # đặt A(i) = v trên cây con gốc id quản lý [l, r]
        if i < l or r < i:
            return
        if l == r:
            ST[id] = v
            return
        mid = (l + r) // 2
        update(id * 2, l, mid, i, v)
        update(id * 2 + 1, mid + 1, r, i, v)
        ST[id] = max(ST[id * 2], ST[id * 2 + 1])

    def get(id, l, r, u, v):           # max các phần tử trong [u, v] thuộc cây con gốc id
        if v < l or r < u:
            return -1                  # lương >= 0 nên -1 đóng vai "âm vô cùng"
        if u <= l and r <= v:
            return ST[id]
        mid = (l + r) // 2
        return max(get(id * 2, l, mid, u, v), get(id * 2 + 1, mid + 1, r, u, v))

    out = []
    pos = 2
    for _ in range(m):
        c, u, v = data[pos], int(data[pos + 1]), int(data[pos + 2])
        pos += 3
        if c == b"S":                  # đọc bằng buffer nên ký tự là bytes: b"S"
            update(1, 1, n, u, v)
        else:
            out.append(get(1, 1, n, u, v))
    print("\n".join(map(str, out)))

main()
```

**Segment tree không đệ quy (bổ sung trong bản Python).** Với m = 10⁵, bản đệ quy gọi hàm vài triệu lần — chậm trong Python. Cài đặt "từ dưới lên" dưới đây dùng vòng lặp thay đệ quy, chạy nhanh hơn vài lần: các lá nằm ở cuối mảng, cập nhật thì đi từ lá ngược lên gốc, truy vấn thì thu hẹp hai đầu đoạn dần lên trên.

```python
import sys

def main():
    data = sys.stdin.buffer.read().split()
    n, m = int(data[0]), int(data[1])
    size = 1
    while size < n:
        size *= 2
    ST = [0] * (2 * size)              # lá của phần tử i (1..n) nằm ở ST[size + i - 1]
    out = []
    pos = 2
    for _ in range(m):
        c, u, v = data[pos], int(data[pos + 1]), int(data[pos + 2])
        pos += 3
        if c == b"S":
            i = size + u - 1
            ST[i] = v
            i //= 2
            while i:                   # đi ngược lên gốc, cập nhật max
                ST[i] = max(ST[2 * i], ST[2 * i + 1])
                i //= 2
        else:
            l, r = size + u - 1, size + v  # nửa mở [l, r)
            res = 0
            while l < r:
                if l & 1:
                    res = max(res, ST[l]); l += 1
                if r & 1:
                    r -= 1; res = max(res, ST[r])
                l //= 2; r //= 2
            out.append(res)
    print("\n".join(map(str, out)))

main()
```
