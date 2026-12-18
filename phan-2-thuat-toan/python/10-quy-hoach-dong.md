# X. QUY HOẠCH ĐỘNG

> 🐍 **Bản Python** — đề bài, ví dụ và ý tưởng giải giữ nguyên theo Cẩm nang; code được viết lại bằng Python và đã chạy thử với ví dụ của đề. Code C++/Pascal gốc: [bản C++](../cpp/10-quy-hoach-dong.md).

> Bản gốc: [thuat_toan_NQV.pdf – trang 78](../thuat_toan_NQV.pdf#page=81)

## 1. quy hoạch động (dp) – bậc thang (k2.4 k3.4 k5.1 k6.3)

### Bài 49. BACTHANG1 – Bậc thang 1 (t9d6)

Bờm chơi trò chơi điện tử Lucky Luke đến màn phải điều khiển Lucky leo lên một cầu thang gồm **n** bậc.Các bậc thang được đánh số từ **1** đến **n** từ dưới lên trên. Lucky có thể đi lên một bậc thang, hoặc nhảy một bước lên hai bậc thang. Biết ban đầu, Lucky đứng ở bậc thang số **1**.

Chơi đến đây, Bờm chợt nảy ra câu hỏi: có bao nhiêu cách để Lucky leo hết được cầu thang? (nghĩa là leo đến bậc thang thứ **n**). Bờm muốn nhờ bạn trả lời câu hỏi này.

**Input:** gồm số nguyên **n** là số bậc của cầu thang **(2 ≤ n ≤ 50).**

**Ouput**: số cách leo lên bậc thứ **n**.

| Input | Output |
|---|---|
| 3 | 2 |

**giải**

n! = 1 \* 2 \* … \* (n – 1) \* n

cài trực tiếp

```python
s = 1
for i in range(1, n + 1):
    s *= i
```

công thức truy hồi

```
n!   = (n – 1)! * n      nếu n > 1
     = 1                 nếu n = 1 (cơ sở)
5!   = 4! * 5
     = (3! * 4) * 5
     = ((2! * 3) * 4) * 5
     = (((1! * 2) * 3) * 4) * 5)
     = ((((1) * 2) * 3) * 4) * 5)
```

gọi f[i] = i!, output = f[n]

```python
f = [0] * (n + 1)
f[1] = 1
for i in range(2, n + 1):
    f[i] = f[i - 1] * i
```

https://youtu.be/1jr1JxNPEUo

**Phương pháp chia để trị:** lập công thức tính kết quả bài toán lớn từ chính kết quả của các bài toán con kích thước nhỏ hơn (công thức truy hồi, đệ quy)

vd:

n! = 1 \* 2 \* … \* (n – 1) \* n

```
n!   = (n – 1)! * n      nếu n > 1
     = 1                 nếu n = 1
5!   = 4! * 5
     = (3! * 4) * 5
     = (2! * 3) * 4 * 5
     = (1! * 2) *3 * 4 * 5
     = 1 * 2 * 3 * 4 * 5
```

xʸ = x \* x \* … \* x (y thừa số x)

```
x^y  = x^(y/2) * x^(y/2)        (nếu y chẵn, y > 0)
     = x^(y/2) * x^(y/2) * x    (nếu y lẻ)
     = 1                        nếu y = 0
```

**Quy hoạch động**: phương án lưu lại kết quả các bài toán con để tính ra kết quả bài toán lớn.

Gọi f[i] là số cách leo lên bậc thang thứ i. output = f[n]

Các cách leo lên bậc ***i*** sẽ thuộc 1 trong 2 loại:

![cầu thang](../hinh/bacthang.png)

- Luke leo lên bậc i-1 và bước thêm một bước. có f[i – 1] cách
- Luke leo lên bậc i-2 và nhảy thêm hai bước, có f[i – 2] cách

Vậy f[i] = f[i – 1] + f[i – 2]

Bài toán cơ sở:

f[2] = 1, bước 1 bước từ bậc 1 lên bậc 2

f[3] = 2, &nbsp;&nbsp;&nbsp;cách 1: bước 1 lần 2 bước,

&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;cách 2: bước 2 lần 1 bước

```python
f = [0] * (n + 2)
f[2], f[3] = 1, 2
for i in range(4, n + 1):
    f[i] = f[i - 1] + f[i - 2]
```

**Code Python mẫu**

```python
import sys, os

def giai(n):
    f = [0] * (max(n, 3) + 1)
    f[2], f[3] = 1, 2
    for i in range(4, n + 1):
        f[i] = f[i - 1] + f[i - 2]
    print(f[n])

def main():
    if os.path.exists("bacthang1.inp"):
        sys.stdin = open("bacthang1.inp", "r")
        sys.stdout = open("bacthang1.out", "w")
    giai(int(sys.stdin.read()))

main()
```

## 2. dp - dãy con tăng dài nhất (t7d2 t7d6)

### Bài 50. LIQLIS – Dãy con tăng dài nhất

Cho dãy **a₁, a₂, .., aₙ** có **n** phần tử. Dãy con của dãy **a** được tạo thành bằng các xóa một số phần tử trong dãy **a** và vẫn giữ nguyên các vị trí còn lại.

Ví dụ cho dãy a: **2 4 6 1 7**
- Dãy **2 1 7** là một dãy con của **a** (xóa **4 6**)
- Dãy **2 4 1** là một dãy con của **a** (xóa **6 7**)
- Dãy **4 2** không phải là một dãy con của **a**.

**Yêu cầu**: Hãy tìm một dãy con tăng có nhiều phần tử nhất của dãy.

**Input**:
- Dòng đầu là số nguyên dương **n (n ≤ 10⁵)**
- Dòng sau gồm **N** số, mỗi số là một số nguyên **aᵢ** của dãy **(|aᵢ| ≤10⁹)**

**Output**
- Dòng đầu ghi số lượng phần tử của dãy con
- Dòng sau ghi chỉ số các phần tử thuộc dãy con.

**Subtask**:
- Sub 1: 40 test từ 1 - 40 = 40 điểm có 50% test có **n ≤ 20;**
- Sub 2: 3 test từ 41 - 43 = 30 điểm có **n ≤ 10³;**
- Sub 3: 3 test từ 44 - 46 = 30 điểm có **n ≤ 10⁵.**

**Ví dụ:**

| Input | Output |
|---|---|
| 10<br>5 <u>**2 3 4**</u> 9 10 <u>**5 6 7**</u> 3 | 6<br>2 3 4 7 8 9 |

**Giải – DAYCON spoj**

**Vét (sub 1)**

x[1..k]: x[i] = j, a[j] phần tử thứ i trong dãy con thỏa đề tìm được.

x[i] = j, x[i - 1] ≤ j ≤ n, a[j] ≥ a[x[i-1]]

**dp (sub 2)**

video liqlis sub2 https://youtu.be/CkeSzADRBr8

<u>**Thuật toán**</u>

**Hàm mục tiêu**: Theo cách nghĩ thông thường

f[i] = độ dài dãy con thỏa đề của dãy các phần tử a[1], a[2], …, a[i]. Output f[n].

→ khó lập công thức truy hồi.

f[i] = độ dài dãy con thỏa đề của dãy các phần tử a[1], a[2], …, a[i] và <u>**có phần tử cuối là a[i]**</u>.

Ví dụ:

5 <u>**2 3 4**</u> 9 10 <u>**5**</u> 6 7 3

f[7] = 4.

Output = max(f[1],f[2], …,f[n])

**Công thức truy hồi**

Dãy con f[i] được xây dựng bằng cách nối thêm phần tử a[i] vào một trong các dãy con f[j] trước đó (j =1 .. i – 1) và a[i] > a[j] . Để dãy con này là dài nhất có thể thì

```
f[i] = max(f[j], j=1..i-1, a[j] < a[i]) + 1;     nếu tồn tại a[j]<a[i]
     = 1      nếu không có a[j]<a[i];     //dãy có chỉ có 1 phần tử a[i]
```

**Cơ sở: f[1] = 1;**

Viết thủ tục **giai**, để tính mảng f[] theo chiến lược quy hoạch động

```python
def giai():
    f[0], f[1] = 0, 1
    for i in range(2, n + 1):
        jmax = 0
        for j in range(1, i):
            if a[j] < a[i] and f[j] > f[jmax]:
                jmax = j
        f[i] = f[jmax] + 1
        t[i] = jmax              # a[i] nối sau a[jmax]
    imax = 1
    for i in range(2, n + 1):
        if f[i] > f[imax]:
            imax = i
    print(f[imax])
    truyvet(imax)
```

<u>**Cài đặt**</u>

Viết thủ tục **truyvet** để xuất các phần tử trong dãy con tìm được, trong thủ tục **giai** bên dưới, ta dùng mảng t[] để lưu vết, với t[i] = j nghĩa là phần tử a[i] sẽ được nối thêm vào sau phần tử a[j] trước đó.

```python
def truyvet(k):
    ds = []
    while k > 0:
        ds.append(k)
        k = t[k]
    print(*reversed(ds))         # đi ngược từ cuối về đầu nên phải đảo lại
```

**Code Python mẫu (sub 2)**

```python
import sys, os

def main():
    if os.path.exists("liqlis.inp"):
        sys.stdin = open("liqlis.inp", "r")
        sys.stdout = open("liqlis.out", "w")
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = [0] + list(map(int, data[1:1 + n]))
    f = [0] * (n + 1)
    t = [0] * (n + 1)
    if n >= 1:
        f[1] = 1
    for i in range(2, n + 1):
        jmax = 0
        ai = a[i]
        for j in range(1, i):
            if a[j] < ai and f[j] > f[jmax]:
                jmax = j
        f[i] = f[jmax] + 1
        t[i] = jmax
    imax = max(range(1, n + 1), key=lambda i: f[i])   # chỉ số đầu tiên có f lớn nhất
    print(f[imax])
    ds = []
    k = imax
    while k > 0:
        ds.append(k)
        k = t[k]
    print(*reversed(ds))

main()
```

**giải, sub3, N ≤ 10⁵.**

video liqlis sub 3 https://youtu.be/v84USQlBeSM

Thuật toán của chúng ta hiện tại có chi phí O(n²) do để tính mỗi f[i], ta phải tìm dãy con tốt nhất trong các dãy đã có (f[1], f[2], …, f[i-1]) để nối a[i] vào mất O(N)

```python
f[0], f[1] = 0, 1
for i in range(2, n + 1):
    jmax = 0
    for j in range(1, i):
        if a[j] < a[i] and f[j] > f[jmax]:
            jmax = j
    f[i] = f[jmax] + 1
    t[i] = jmax
```

Để chạy được với n = 10⁵, ta phải cải tiến tìm ***jmax*** trong **log(N)**.

Xét ví dụ sau:

Ý tưởng như sau:

```
a[]      5    2    4    3    8    12    5    11    10    3
f[]      1    1    2    2    3     4    3     4
-------------------------------------------------------------
Chỉ số   1    2    3    4    5     6    7     8     9    10
```

Để tính f[9] (có a[9] = 10), ta có 2 phương án tối ưu là nối a[9] vào sau a[5] hoặc vào sau a[7] đều có độ dài là 3. Ta nhận thấy, để tính f[9] thì việc lưu lại f[5] là thừa thãi (vì đã có f[7] cũng dài 3 nhưng a[7] lại nhỏ hơn nên dễ nối a[9] vào sau hơn). **Ta nghĩ đến việc, với mỗi độ dài, chỉ cần lưu lại 1 dãy con tốt nhất (có phần tử cuối cùng nhỏ nhất).**

Tạo mảng b[], với b[i] = chỉ số phần tử cuối cùng của <u>dãy con độ dài i</u>. với mỗi dãy con, ta luôn chọn phần tử cuối cùng có giá trị nhỏ nhất. Ví dụ b[3] = 7

![mảng b](../hinh/liqlis-b.png)

Ta sẽ cập nhật mảng b[] cùng với việc tính mảng f[],

khi tính f[i], ta sẽ tìm trên mảng b[] phần tử thứ k lớn nhất và a[b[k]] < a[i]. Để ý a[b[1]], a[b[2]], … là 1 dãy tăng dần nên có thể áp dụng tìm kiếm nhị phân.

Khi đó jmax=b[k].

**cài đặt** — trong Python dùng `bisect_left` trên list các **giá trị** cuối (luôn tăng dần) thay cho hàm `bs` tự viết. `bisect_left` tìm vị trí đầu tiên ≥ a[i], tức đúng bằng số dãy có phần tử cuối **nhỏ hơn** a[i].

```python
from bisect import bisect_left

def giai():
    gt = []                      # gt[k]  = giá trị cuối NHỎ NHẤT của dãy con tăng độ dài k + 1
    cs = []                      # cs[k]  = chỉ số của phần tử cuối đó (mảng b[] trong lời giải)
    for i in range(1, n + 1):
        k = bisect_left(gt, a[i])          # số dãy có phần tử cuối < a[i]  (tăng NGHIÊM NGẶT)
        t[i] = cs[k - 1] if k > 0 else 0   # nối a[i] sau dãy dài nhất có thể
        if k == len(gt):
            gt.append(a[i]); cs.append(i)
        else:
            gt[k] = a[i]; cs[k] = i
    print(len(gt))
    truyvet(cs[-1])
```

**Code Python mẫu, sub 3** (n = 10⁵ chạy khoảng 0,1 giây)

```python
import sys, os
from bisect import bisect_left

def main():
    if os.path.exists("liqlis.inp"):
        sys.stdin = open("liqlis.inp", "r")
        sys.stdout = open("liqlis.out", "w")
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = [0] + list(map(int, data[1:1 + n]))
    t = [0] * (n + 1)
    gt, cs = [], []
    for i in range(1, n + 1):
        x = a[i]
        k = bisect_left(gt, x)
        t[i] = cs[k - 1] if k > 0 else 0
        if k == len(gt):
            gt.append(x); cs.append(i)
        else:
            gt[k] = x; cs[k] = i
    print(len(gt))
    ds = []
    k = cs[-1]
    while k > 0:
        ds.append(k)
        k = t[k]
    print(*reversed(ds))

main()
```

## 3. Dp – nhiều mảng (t10d4 t9d5)

### Bài 51. LINEGAME – Trò chơi với băng số

Trò chơi với băng số là trò chơi tham gia trúng thưởng được mô tả như sau: Có một băng hình chữ nhật được chia ra làm **n** ô vuông, đánh số từ trái qua phải bắt đầu từ **1**. Trên ô vuông thứ **i** người ta ghi một số nguyên dương **aᵢ, i = 1, 2, ..., n**. Ở một lượt chơi, người tham gia trò chơi được quyền lựa chọn một số lượng tùy ý các ô trên băng số. Giả sử theo thứ tự từ trái qua phải, người chơi lựa chọn các ô **i₁, i₂, ..., iₖ**. Khi đó điểm số mà người chơi đạt được sẽ là: **ai₁ - ai₂ + ai₃ – ai₄ + ... + (-1)^(k-1) aiₖ**

**Yêu cầu:** Hãy tính số điểm lớn nhất có thể đạt được từ một lượt chơi.

**Input**
- Dòng đầu tiên chứa số nguyên dương **n (n ≤ 10⁶)** là số lượng ô của băng số;
- Dòng thứ hai chứa n số nguyên dương **a₁, a₂, ..., aₙ (aᵢ ≤ 10⁴, i = 1, 2, ..., n)** ghi trên băng số. Các số liên tiếp trên cùng dòng được ghi cách nhau bởi ít nhất một dấu cách.

**Output:** Một số nguyên duy nhất là số điểm lớn nhất có thể đạt được từ một lượt chơi.

**Ràng buộc:** 60% số test ứng với 60% số điểm của bài có **1 ≤ n ≤ 20.**

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 7<br>4 9 2 4 1 3 7 | 17 | ![Những ô được chọn](../hinh/linegame.png) |

**giải**

2. Nghe giảng: https://youtu.be/EPJkIDU81Yw

- Gọi f[i] là tổng lớn nhất khi giải bài toán từ a₁, a₂, … aᵢ sao cho số hạng cuối cùng của dãy con được chọn mang dấu + phía trước
- g[i] tổng lớn nhất khi giải bài toán từ a₁, a₂, …, aᵢ₋₁, aᵢ sao cho số hạng cuối cùng mang dấu –

output = max(f[n],g[n])
- f[0]:=0;g[0]:=0;
- f[i] = max(f[i-1], g[i-1] + a[i])
- g[i] = max(g[i-1], f[i-1] – a[i])

f[i], g[i] chỉ dùng f[i-1], g[i-1] nên **không cần mảng**: giữ hai biến f, g là đủ — với n = 10⁶, Python tiết kiệm được nhiều bộ nhớ và thời gian.

**Code Python**

```python
import sys

def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    f = g = 0                    # f[i], g[i] chỉ phụ thuộc f[i-1], g[i-1] -> giữ 2 biến là đủ
    for x in map(int, data[1:1 + n]):
        f, g = max(f, g + x), max(g, f - x)    # gán đồng thời: vế phải dùng giá trị CŨ
    print(max(f, g))

main()
```

## 4. dp cái túi (t11d4 2.7)

### Bài 52. BBAG – Cái túi

![cái túi](../hinh/bbag-tui.png)

Trong siêu thị có **n** đồ vật, vật thứ **i** có trọng lượng **w[i]** và giá trị **v[i].** Một tên trộm đột nhập vào siêu thị, tên trộm mang theo một cái túi có thể mang được trọng lượng tối đa **m**.

**Yêu cầu**: cho biết tên trộm sẽ lấy đi những gói hàng nào để được tổng giá trị lớn nhất.

**Input**
- Dòng 1 chứa 2 số **n, m (n ≤ 2000, m ≤ 2000).**
- **n** dòng tiếp theo, dòng thứ **i** chứa 2 số nguyên dương **w[i], v[i] (w[i], v[i] ≤ 1000)**

**Output**
- Ghi giá trị lớn nhất tên trộm có thể lấy
- Dòng thứ hai ghi số lượng gói hàng lấy được **k.**
- Dòng thứ ba ghi **k** số là chỉ số những gói bị lấy.

**Giới hạn**: 75% test có m < 1000.

**Ví dụ:**

| Input | Output |
|---|---|
| 5 11<br>3 3<br>3 4<br>5 4<br>9 10<br>4 5 | 12<br>3<br>1 2 5 |

**giải**

**f[i][j]** = tổng giá trị lớn nhất của túi khi xét từ vật **1** đến vật **i** và tổng khối lượng chưa vượt quá **j.**

**Output** = f[n][m]

**Tính f[i][j]** : vật đang xét là vật có trọng lượng **wᵢ**, với trọng lượng của túi không được quá **j**. Có 2 khả năng xảy ra :

\* Nếu chọn vật **i** đưa vào túi, trọng lượng túi trước đó phải **≤ j-w[i].** Tổng giá trị lớn nhất của túi lúc này là **f[i][j] = f[i-1][j-w[i]) + v[i]**

\* Nếu không chọn **wᵢ**, trọng lượng của túi là như cũ (trước khi chọn wᵢ): **f[i][j] = f[i-1][j].**

**f[i][j]=max(f[i-1][j-w[i]] + v[i], f[i-1][j])**

**Cơ sở**

Dễ thấy **f[0][j]** là giá trị lớn nhất có thể có bằng cách xét 0 gói → **f[0][j] = 0**

![bảng f](../hinh/bbag-bang.png)

**Truy vết**

1. Nếu **f[n][m] = f[n-1][m]** thì tức là không chọn gói thứ **n**, ta truy tiếp **f[n – 1][m]**
2. Nếu **f[n][m] <> f[n-1][m]** thì tức là có chọn gói thứ **n** và truy tiếp **f[n-1][m – w[n]].**

Cứ tiếp tục cho tới khi truy lên tới hàng 0.

![truy vết trên bảng f](../hinh/bbag-truyvet.png)

**Code Python mẫu**

Bảng f có n × m = 4·10⁶ ô: hai vòng `for` lồng nhau trong Python mất vài giây. Code dưới đây tính **cả một hàng** bằng list comprehension trên `zip` (nhanh hơn nhiều lần), và lưu mỗi hàng bằng `array` để đỡ tốn bộ nhớ (cần giữ cả bảng để truy vết). Truy vết đi từ vật n về vật 1 nên in ra theo thứ tự tăng dần bằng `sorted`.

```python
import sys, os
from array import array

def main():
    if os.path.exists("bbag.inp"):
        sys.stdin = open("bbag.inp", "r")
        sys.stdout = open("bbag.out", "w")
    data = list(map(int, sys.stdin.buffer.read().split()))
    n, m = data[0], data[1]
    w = [0] + data[2:2 + 2 * n:2]
    v = [0] + data[3:3 + 2 * n:2]

    f = [array("i", [0]) * (m + 1)]          # f[0][j] = 0; mỗi hàng là array 4 byte/phần tử
    for i in range(1, n + 1):
        prev, wi, vi = f[i - 1], w[i], v[i]
        # j < w[i]: không lấy được vật i; j >= w[i]: max(không lấy, lấy)
        # zip(prev[wi:], prev) ghép từng cặp (f[i-1][j], f[i-1][j - w[i]])
        moi = list(prev[:wi]) + [x if x >= y + vi else y + vi for x, y in zip(prev[wi:], prev)]
        f.append(array("i", moi))
    print(f[n][m])

    res = []                                   # truy vết
    i, j = n, m
    while i > 0 and f[i][j] > 0:
        if f[i - 1][j] != f[i][j]:             # có lấy vật i
            res.append(i)
            j -= w[i]
        i -= 1
    print(len(res))
    print(*sorted(res))

main()
```

## 5. dp-xâu con chung (k5.5)

### Bài 53. QBSTR – Xâu con chung dài nhất

Xâu ký tự **X** được gọi là xâu con của xâu ký tự **Y** nếu ta có thể xoá đi một số ký tự trong xâu **Y** để được xâu **X.**

Cho biết hai xâu ký tự **A** và **B** <u>**ít hơn 255**</u> kí tự, hãy tìm xâu ký tự **C** có độ dài lớn nhất và là con của cả **A** và **B.**

**Input**
- Dòng 1: chứa xâu **A**
- Dòng 2: chứa xâu **B**

**Output:**
- Dòng một ghi độ dài xâu **C** tìm được.
- Dòng hai ghi xâu **C**

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| abc1def2ghabci3<br>abcdefghi123 | 10<br>abcdefghi3 | **abc**1**def**2**gh**abc**i3**<br>**abcdefghi**12**3** |

**Giải XAUCHUNG SPOJ**

https://youtu.be/j8v_qX5i-AU

<u>**Thuật toán**</u>

Gọi f[i][j] là độ dài xâu con chung dài nhất của xâu A(i) gồm i kí tự đầu của Avà xâu B(j) gồm j kí tự đầu của B. Ví dụ:

A = <u>a **d c** e **f** g a</u> b c

B = <u>**d c** h **f** k</u> b

f[7][5] = 3

Output = f[m][n], với m là độ dài của xâu A, n là độ dài của xâu B

**Công thức truy hồi**

**f[i][j] = f[i-1][j-1] + 1 nếu x[i] = y[j]**

Ví dụ: f[8][6] = f[7][5] + 1 (do x[8] = y[6] nên nối thêm 1 kí tự vào sau xâu con chung trước đó)

**f[i][j] = max(f[i-1][j], f[i][j-1]) nếu x[i] <>y[j]**

Ví dụ: f[7][4] = max(f[6][4], f[7][3]) = 3

A = <u>a **d c** e **f** g a</u> b c

B = <u>**d c** h **f**</u> k b

**Cơ sở:** f[0][j] = f[i][0] = 0. (i = 0...m, j=0...n, m, n lần lượt là độ dài của A và B)

**truy vết**

ví dụ:

X='abc1d'

Y='aebfcgd'

![truy vết bảng f](../hinh/qbstr-truyvet.png)

**Code Python mẫu**

```python
import sys, os

def main():
    if os.path.exists("qbstr.inp"):
        sys.stdin = open("qbstr.inp", "r")
        sys.stdout = open("qbstr.out", "w")
    x = " " + sys.stdin.readline().rstrip("\r\n")    # thêm ' ' để đánh số từ 1
    y = " " + sys.stdin.readline().rstrip("\r\n")
    m, n = len(x) - 1, len(y) - 1
    f = [[0] * (n + 1) for _ in range(m + 1)]
    for i in range(1, m + 1):
        for j in range(1, n + 1):
            if x[i] == y[j]:
                f[i][j] = f[i - 1][j - 1] + 1
            else:
                f[i][j] = max(f[i - 1][j], f[i][j - 1])
    print(f[m][n])

    k = []                                     # truy vết
    res, i, j = f[m][n], m, n
    while res != 0:
        if x[i] == y[j]:
            k.append(x[i])
            res -= 1
            i -= 1; j -= 1
        elif f[i - 1][j] == res:
            i -= 1
        else:
            j -= 1
    print("".join(reversed(k)))

main()
```

## 6. Dp xâu đối xứng

### Bài 54. NKPALIN – Xâu con đối xứng

Một chuỗi được gọi là đối xứng (palindrome) nếu như khi đọc chuỗi này từ phải sang trái cũng thu được chuỗi ban đầu.

**Yêu cầu**: tìm một chuỗi con đối xứng dài nhất của một chuỗi **s** cho trước. Chuỗi con là chuỗi thu được khi xóa đi một số ký tự từ chuỗi ban đầu.

**Input**: Gồm một dòng duy nhất chứa chuỗi **s**, chỉ gồm những chữ cái in thường.

**Output**: Gồm một dòng duy nhất là một xâu con đối xứng dài nhất của xâu **s**. Nếu có nhiều kết quả, chỉ cần in ra một kết quả bất kỳ.

**Giới hạn**: Chuỗi **s** có độ dài không vượt quá **2000**.

**Ví dụ:**

| Input | Output |
|---|---|
| lmevxeyzl | level |

**Giải dp, DOIXUNG**

Gọi f[i][j] là độ dài xâu con đối xứng dài nhất của đoạn s[i...j]. Output = f[1][ n]
- f[i][j] = f[i+1][j-1] + 2 nếu s[i] = s[j] &nbsp;&nbsp;&nbsp;&nbsp; lm**e**<u>vx</u>**e**yzl &nbsp;&nbsp; f[3][6]=f[4][5]+2
- f[i][j] = max(f[i+1][j], f[i][j-1]) nếu s[i] <> s[j] &nbsp;&nbsp;&nbsp;&nbsp; l<u>**mevxe**</u>yzl &nbsp;&nbsp; l<u>**mevxey**</u>zl

**Cơ sở**: f[i][i] = 1

Chú ý thứ tự tính bảng f. Ta tính từ hàng (n-1) về hàng 1, cột từ trái qua phải (i+1) đến n.

![thứ tự tính bảng f](../hinh/nkpalin-thutu.png)

**truy vết**
- f[i][j] = f[i+1][j-1] + 2 nếu s[i] = s[j]
- f[i][ j] = max(f[i+1][j], f[i][j-1]) nếu s[i] <> s[j]

![truy vết bảng f, f[1][9] = 5](../hinh/nkpalin-truyvet.png)

**Code Python mẫu**

n = 2000 thì có khoảng 2·10⁶ ô cần tính — khoảng 1 giây với Python. Mẹo trong code: chỉ tính trên list `row` của hàng hiện tại (truy cập nhanh), xong hàng mới chuyển sang `array("h")` để giữ lại cho bước truy vết với ít bộ nhớ.

Với ví dụ của đề, cách truy vết này (giống code C++ gốc) in ra `lexel` — cũng là một xâu con đối xứng dài 5 của `lmevxeyzl`, hợp lệ vì đề cho phép in kết quả bất kỳ.

```python
import sys
from array import array

def main():
    s = " " + sys.stdin.readline().strip()     # đánh số từ 1
    n = len(s) - 1
    # f[i][j], 1 <= i <= j <= n; thêm hàng n + 1 và cột 0 toàn số 0 để khỏi kiểm tra biên
    f = [None] * (n + 2)
    f[n + 1] = array("h", [0]) * (n + 2)       # 'h': số nguyên 2 byte, đủ cho giá trị <= 2000
    for i in range(n, 0, -1):
        duoi = f[i + 1]
        row = [0] * (n + 2)
        row[i] = 1
        si = s[i]
        for j in range(i + 1, n + 1):
            if si == s[j]:
                row[j] = duoi[j - 1] + 2
            else:
                row[j] = duoi[j] if duoi[j] > row[j - 1] else row[j - 1]
        f[i] = array("h", row)

    res = []                                   # truy vết
    i, j = 1, n
    while i <= n and j >= i:
        if s[i] == s[j]:
            res.append(s[i])
            i += 1; j -= 1
        elif f[i][j] == f[i + 1][j]:
            i += 1
        else:
            j -= 1
    nua = "".join(res)
    # độ dài lẻ thì ký tự giữa chỉ in một lần
    print(nua + (nua[::-1] if f[1][n] % 2 == 0 else nua[-2::-1]))

main()
```
