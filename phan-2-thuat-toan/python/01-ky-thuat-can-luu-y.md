# I. CÁC KỸ THUẬT CẦN LƯU Ý

> 🐍 **Bản Python** — đề bài, ví dụ và ý tưởng giải giữ nguyên theo Cẩm nang; code được viết lại bằng Python và đã chạy thử với ví dụ của đề. Code C++/Pascal gốc: [bản C++](../cpp/01-ky-thuat-can-luu-y.md).

> Cẩm nang thuật toán – tài liệu lý thuyết dành cho học sinh chuyên Tin · https://oj.chuyentin.pro/contest/thuattoan
> Bản gốc: [thuat_toan_NQV.pdf – trang 1](../thuat_toan_NQV.pdf#page=4)

## 1. Môi trường lập trình, nhập/xuất file

Python cài từ https://www.python.org (khi cài nhớ tích **Add Python to PATH**). Viết code bằng IDLE (có sẵn khi cài Python), Thonny, hoặc VS Code. Chạy thử: `python TENBAI.py`.

Đọc/ghi file: kiểm tra file `.inp` có tồn tại không, có thì gán lại `sys.stdin`/`sys.stdout` — chương trình vừa chạy thử bằng bàn phím được, vừa nộp bài được (xem Phần 1 – Bài 1).

### Bài 1. FDTHCN – Diện tích hình chữ nhật (nhập/xuất từ file)

```python
import sys, os

def main():
    if os.path.exists("dthcn.inp"):          # có file thì đọc/ghi file, không thì bàn phím
        sys.stdin = open("dthcn.inp", "r")
        sys.stdout = open("dthcn.out", "w")
    cd, cr = map(int, sys.stdin.read().split())
    print(cd * cr)

main()
```

## 2. Đọc xâu có dấu cách: đọc theo dòng

### Bài 2. CBXAUMAX – Xâu lớn nhất và dài nhất

Cho **N** xâu **a₁, a₂, a₃, a₄, …, a_N**.

**Yêu cầu:**
1. Tìm xâu lớn nhất theo thứ tự từ điển.
2. Tìm xâu dài nhất.

**Input:**
- Dòng 1: số **N (N ≤ 1000)**
- **N** dòng sau: mỗi dòng chứa một xâu.

**Output**
- Dòng 1: xâu lớn nhất.
- Dòng 2: xâu dài nhất.

**Giới hạn**: 50% test các xâu không chứa dấu cách (khoảng trắng) bên trong các xâu

**Ví dụ:**

| Input | Output |
|---|---|
| 4<br>Truong<br>Luong<br>The<br>Vinh | Vinh<br>Truong |
| 4<br>tin hoc tre<br>tinhoctre.vn<br>lap trinh thieu nhi<br>chuyentinpro | tinhoctre.vn<br>lap trinh thieu nhi |

**Giải**
- Nếu đọc bằng `sys.stdin.read().split()` thì dấu cách bị dùng để tách → mất dấu cách bên trong xâu.
- Dùng `input()` / `sys.stdin.readline()` để đọc **cả dòng**, kể cả dấu cách; nhớ cắt ký tự xuống dòng ở cuối (`rstrip("\r\n")`).

Tạo list ***a***, mỗi phần tử ***a[i]*** lưu 1 xâu (Python đánh chỉ số từ 0).

```python
import sys
input = sys.stdin.readline

n = int(input())
a = [input().rstrip("\r\n") for _ in range(n)]   # mỗi dòng một xâu, giữ nguyên dấu cách
```

| a[] | Truong | Luong | The | Vinh | | … | |
|---|---|---|---|---|---|---|---|
| | 0 | 1 | 2 | 3 | 4 | … | 999 |

1) Gọi ***vt_max*** là **chỉ số** của phần tử lớn nhất cần tìm, lúc đầu xem a[0] là xâu lớn nhất, khởi tạo ***vt_max = 0***;

Duyệt qua a[1], …, a[n-1], so sánh từng phần tử a[i] với a[vt_max], nếu a[i] > a[vt_max] thì cập nhật vt_max = i

2) Tương tự đặt ***dmax*** là chỉ số xâu dài nhất cần tìm, lúc đầu xem ***a[0]*** là xâu dài nhất, khởi tạo ***dmax = 0***

Duyệt qua ***a[1], …, a[n-1],*** so sánh độ dài từng phần tử a[i] với a[dmax], nếu len(a[i]) > len(a[dmax]) thì cập nhật dmax = i.

**Code Python**

```python
import sys, os

def main():
    if os.path.exists("cbxaumax.inp"):
        sys.stdin = open("cbxaumax.inp", "r")
        sys.stdout = open("cbxaumax.out", "w")
    input = sys.stdin.readline
    n = int(input())
    a = [input().rstrip("\r\n") for _ in range(n)]

    vt_max = 0                                   # chỉ số xâu lớn nhất
    for i in range(1, n):
        if a[i] > a[vt_max]:
            vt_max = i
    dmax = 0                                     # chỉ số xâu dài nhất (gặp trước thì giữ)
    for i in range(1, n):
        if len(a[i]) > len(a[dmax]):
            dmax = i
    print(a[vt_max])
    print(a[dmax])
    # Cách ngắn: print(max(a)); print(max(a, key=len))  — max trả về phần tử ĐẦU TIÊN đạt max

main()
```

## 3. Đọc input không biết số dòng

### Bài 3. TONGDSN – Tổng dãy số nguyên

Cho một danh sách các số nguyên. Yêu cầu tính tổng các số nguyên đó.

**Input:** gồm nhiều dòng, mỗi dòng ghi 1 số nguyên không quá 1000, có không quá 10⁵ dòng.

**Output**: ghi tổng các số nguyên

**Ví dụ:**

| Input | Output |
|---|---|
| 1<br>3<br>2 | 6 |
| 5<br>2<br>4<br>1<br>7 | 19 |

**Giải**

Đọc **toàn bộ** dữ liệu bằng `sys.stdin.read().split()` rồi cộng — không cần biết có bao nhiêu dòng.

**Code Python**

```python
import sys
print(sum(map(int, sys.stdin.read().split())))   # đọc tới hết dữ liệu, không cần biết số dòng
```

## 4. Chuyển xâu chữ số thành số nguyên

### Bài 4. TONGSN – Tổng các số nguyên

Cho một xâu **S** gồm các chữ cái **'a' … 'z'** và các ký tự chữ số **'0' … '9'**. Tính tổng các số nguyên được tạo bởi các đoạn con kí tự số liên tiếp trong xâu **S**.

**Input**: xâu **S**, không có quá **15** kí tự số liên tiếp, độ dài không quá **10⁵** kí tự

**Output**: tổng các số nguyên lấy ra từ xâu **S**

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| a12b543cd7 | 562 | 12 + 543 + 7 = 562 |

**Giải**

mỗi ký tự có 1 mã ASCII cố định, vd: 'A' là 65, 'a' là 97, …, '0' là 48, '1' là 49, …, '9' là 57

hàm **ord(c)** để lấy mã ASCII của kí tự c, vd: ord('1') là 49, ord('A') là 65 (ngược lại `chr(65)` là 'A')

chuyển 1 kí tự số c thành 1 số x

```python
x = ord(c) - 48          # hoặc ord(c) - ord("0"), hoặc int(c)
```

để nối 1 chữ số k vào sau số nguyên x ta dùng công thức x * 10 + k

12 * 10 + 3 = 123

Viết hàm **xau_thanh_so(x)** để tạo ra số nguyên từ xâu x

lấy từng đoạn con chữ số trong xâu s để chuyển thành số nguyên và cộng.

**code**

```python
def xau_thanh_so(x):
    s = 0
    for c in x:
        s = s * 10 + (ord(c) - 48)
    return s                       # Python có sẵn int(x), viết tay để hiểu cách làm

def giai(s):
    res = 0
    t = ""
    for c in s:
        if "0" <= c <= "9":
            t += c
        else:
            if t != "":
                res += xau_thanh_so(t)
            t = ""
    if t != "":                    # đừng quên số ở cuối xâu
        res += xau_thanh_so(t)
    print(res)

giai(input().strip())
```

**Lưu ý**

Python có sẵn **int(s)** để chuyển xâu chữ số thành số nguyên (kể cả rất dài, không lo tràn số), và `re.findall(r"\d+", s)` lấy mọi đoạn chữ số: cả bài chỉ cần `print(sum(map(int, re.findall(r"\d+", s))))`. Viết tay như trên để hiểu cách làm và dùng được khi cần xử lý từng chữ số.

## 5. Chuyển số thành xâu

> **Công dụng**: chuyển số số nguyên thành xâu kí tự
> Trong Python dùng **str(x)**.

### Bài 5. FINDDIGIT – Tìm chữ số thứ N

Cho hai số tự nhiên **A** và **N**. Viết liên tiếp các số tự nhiên từ số **A** và cùng tính chẵn lẻ với **A** trên một đường thẳng.

**Yêu cầu:** chữ số thứ **N** là bao nhiêu.

**Input**: Dữ liệu nhập vào từ bàn phím gồm hai dòng:
- Dòng thứ nhất chứa một số tự nhiên **A**
- Dòng thứ hai chứa một số tự nhiên **N (A, N ≤ 10⁹)**

**Output**: In ra màn hình một số duy nhất là số ở vị trí thứ **N.**

**Giới hạn:**
- 75% số test có **N ≤ 10⁴.**
- 25% số test còn lại không có giới hạn gì thêm

**Ví dụ:**

| Input | Output | Giải thích |
|---|---|---|
| 12<br>3 | 1 | Khi A = 12, N = 3 thì ta có dãy số 12141618202224 ….<br>Số ở vị trí thứ 3 là 1. |
| 7<br>8 | 5 | Khi A = 7, N = 8 thì ta có dãy 7911131517 …<br>Số ở vị trí thứ 8 là 5. |

**giải, sub1, cách 1, dùng str()**

tạo ra xâu chứa dãy chữ số như mô tả đề bài

xuất kí tự thứ K

**Đủ 100% (bổ sung trong bản Python):** N tới 10⁹ thì không tạo được cả xâu. Chia các số thành nhóm có cùng số chữ số d: trong nhóm, các số cách nhau 2, đếm được có bao nhiêu số → biết nhóm chiếm bao nhiêu chữ số. Trừ dần N cho tới khi rơi vào một nhóm, rồi tính thẳng số thứ mấy và chữ số thứ mấy của số đó.

**Code Python**

```python
def sub1(a, k):
    parts, length = [], 0
    i = a
    while length < k:              # nối các số a, a+2, a+4, ... tới khi đủ k chữ số
        si = str(i)
        parts.append(si)
        length += len(si)
        i += 2
    s = "".join(parts)             # gom list rồi join: nhanh hơn s = s + si
    print(s[k - 1])

def full(a, k):                    # đủ 100%: nhảy qua từng nhóm số có cùng số chữ số
    i, d = a, len(str(a))
    while True:
        hi = 10 ** d - 1           # số lớn nhất có d chữ số
        last = hi if (hi - i) % 2 == 0 else hi - 1     # số cuối cùng tính chẵn lẻ với i
        cnt = (last - i) // 2 + 1
        if cnt * d >= k:
            num = i + (k - 1) // d * 2
            print(str(num)[(k - 1) % d])
            return
        k -= cnt * d
        i = last + 2
        d += 1

import sys
a, k = map(int, sys.stdin.read().split())
if k <= 10**4:
    sub1(a, k)
else:
    full(a, k)
```

## 6. Độ phức tạp (chi phí) thuật toán

*(Mục này để trống trong bản gốc.)*
