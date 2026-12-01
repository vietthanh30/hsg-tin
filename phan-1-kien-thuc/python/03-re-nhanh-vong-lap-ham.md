# Bài 3. Rẽ nhánh, vòng lặp, hàm, đệ quy

## 1. Rẽ nhánh

```python
d = 8
if d >= 9:
    print("Gioi")
elif d >= 7:
    print("Kha")
else:
    print("TB")

# biểu thức điều kiện: gọn cho các phép chọn đơn giản
a, b = 3, 7
mx = a if a > b else b          # hoặc max(a, b)
print(mx)

# Python không có switch (match-case chỉ có từ 3.10) -> dùng dict, vừa gọn vừa nhanh
bo_sung = {"A": "T", "T": "A", "G": "C", "C": "G"}   # bài DNA
print(bo_sung["A"])
print("".join(bo_sung[c] for c in "ATGC"))            # TACG
# hoặc dùng str.translate cho cả xâu (nhanh nhất):
print("ATGC".translate(str.maketrans("ATGC", "TACG")))
```

> Python so sánh được dạng chuỗi: `if 1 <= x <= n:` thay cho `x >= 1 && x <= n`.

## 2. Vòng lặp và tách chữ số

Tách chữ số là thao tác xuất hiện **rất nhiều** (MQSO, TONGCS1, TSDB, TIMSO6…). Python có hai cách:

```python
n = 2019
# Cách 1: chia lấy dư (giống C++)
s = cnt = rev = 0
t = n
while t > 0:
    d = t % 10              # chữ số hàng đơn vị
    s += d; cnt += 1
    rev = rev * 10 + d      # số đảo ngược
    t //= 10
print(s, cnt, rev)          # 12 4 9102

# Cách 2: đổi sang xâu (ngắn, thường còn NHANH hơn trong Python)
st = str(n)
print(sum(map(int, st)), len(st), int(st[::-1]))   # 12 4 9102
```

**Lưu ý:** với cách 1, `n = 0` cho `cnt = 0` → xử lý riêng; cách 2 thì `str(0) = "0"` có 1 chữ số, tự đúng. Số âm: `str(-12)` có dấu `-` → dùng `str(abs(n))`.

### `for` trong Python

```python
for i in range(5):            print(i, end=" ")   # 0 1 2 3 4
print()
for i in range(1, 11, 3):     print(i, end=" ")   # 1 4 7 10
print()
for i in range(10, 0, -2):    print(i, end=" ")   # 10 8 6 4 2
print()
a = [5, 7, 9]
for i, x in enumerate(a):     print(i, x)          # chỉ số và giá trị
for x, y in zip(a, a[1:]):    print(x, y)          # các cặp liền kề
```

`for ... else`: khối `else` chạy khi vòng lặp **không** bị `break` — tiện cho "tìm không thấy":

```python
n = 91
for i in range(2, n):
    if n % i == 0:
        print("chia het cho", i)
        break
else:
    print("nguyen to")
```

## 3. Hàm

```python
def is_prime(n):                     # O(sqrt n)
    if n < 2:
        return False
    i = 2
    while i * i <= n:
        if n % i == 0:
            return False
        i += 1
    return True

def digit_square_sum(n):             # bài TSDB
    return sum(int(c) ** 2 for c in str(n))

def doi_cho(a, b):                   # Python trả về NHIỀU giá trị bằng tuple
    return b, a

x, y = doi_cho(1, 2)
x, y = y, x                          # đổi chỗ không cần hàm
print(x, y, is_prime(97))

n = 11
n += 1
while not is_prime(digit_square_sum(n)):   # số đặc biệt nhỏ nhất > 11
    n += 1
print(n)                                    # 12
```

- **Truyền tham số:** `list`, `dict`, `set` được truyền "tham chiếu" — sửa bên trong hàm (`a.append`, `a[i] = ...`) thì biến bên ngoài **cũng đổi**, và **không tốn thời gian sao chép**. `int`, `str`, `tuple` thì không sửa được tại chỗ → trả kết quả về bằng `return`.
- **Bẫy giá trị mặc định:** `def f(a=[])` dùng chung **một** list cho mọi lần gọi. Viết `def f(a=None)` rồi `if a is None: a = []`.
- **Biến toàn cục:** muốn **gán lại** biến toàn cục trong hàm phải khai báo `global x`; chỉ đọc hoặc sửa phần tử list thì không cần.

## 4. Đệ quy

```python
import sys
sys.setrecursionlimit(10000)          # mặc định chỉ ~1000 tầng!

def gcd_rec(a, b):
    return a if b == 0 else gcd_rec(b, a % b)

def power(a, n, m):                   # a^n mod m, O(log n)
    if n == 0:
        return 1 % m
    h = power(a, n // 2, m)
    h = h * h % m
    return h * (a % m) % m if n % 2 else h

print(gcd_rec(30, 40), power(2, 10, 1000))   # 10 24
import math
print(math.gcd(30, 40), pow(2, 10, 1000))    # có sẵn, nên dùng
```

> **Đệ quy trong Python rất "đắt":** mặc định chỉ cho ~1000 tầng (vượt → `RecursionError`). Tăng `setrecursionlimit(10**6)` thì lại có thể **tràn stack thật** và chương trình chết không báo lỗi. Đệ quy sâu (DFS trên bảng 1000×1000, QHĐ có nhớ trên 10^5 trạng thái) → **viết lại bằng vòng lặp / BFS / stack tự quản lý**. Đệ quy nông (quay lui n ≤ 20, chia đôi log n tầng) thì dùng thoải mái.

```python
# DFS bằng stack tự quản lý, thay cho đệ quy
def dem_thanh_phan(g, n):            # g: danh sách kề, đỉnh 0..n-1
    seen = [False] * n
    cnt = 0
    for s in range(n):
        if seen[s]:
            continue
        cnt += 1
        seen[s] = True
        st = [s]
        while st:
            u = st.pop()
            for v in g[u]:
                if not seen[v]:
                    seen[v] = True
                    st.append(v)
    return cnt

print(dem_thanh_phan([[1], [0], [3], [2], []], 5))   # 3
```

---

## Bài tập

**3.1.** Nhập n (n ≤ 10^18). In số chữ số, tổng chữ số, chữ số lớn nhất.

**3.2.** In mọi số nguyên tố trong đoạn [a, b] với b - a ≤ 1000, b ≤ 10^12. *(1001 số × √10^12 = 10^6 phép chia mỗi số là quá chậm cho Python nếu làm ngây thơ — hãy dừng sớm khi gặp ước, và chỉ thử các số lẻ.)*

**3.3. (TSDB – HSG 2018)** Số đặc biệt là số có tổng bình phương các chữ số là số nguyên tố. Tìm số đặc biệt nhỏ nhất lớn hơn n.

**3.4. (TICHDU – HSG 2016)** Tính tích các số trong đoạn [a, b] chia lấy dư cho c (b ≤ 10^4, c ≤ 10^9).

<details><summary>Lời giải 3.1</summary>

Tách chữ số bằng `% 10` và `// 10`, vòng `while True ... break` thay cho do-while của C++ để n = 0 vẫn có 1 chữ số.

```python
n = int(input())
dem = tong = lon = 0
while True:                   # giống do-while: n = 0 vẫn đếm được 1 chữ số
    d = n % 10
    dem += 1
    tong += d
    lon = max(lon, d)
    n //= 10
    if n == 0:
        break
print(dem, tong, lon)
# Cách ngắn: s = input().strip(); print(len(s), sum(map(int, s)), max(s))
```

</details>

<details><summary>Lời giải 3.2</summary>

Như C++, nhưng chạy chậm hơn: ở đoạn khó nhất gần 10^12, máy mình đo khoảng 0,7 giây. Hai mẹo bắt buộc: chỉ thử ước lẻ (`range(3, ..., 2)`) và `return` ngay khi gặp ước.

```python
from math import isqrt

def la_nguyen_to(x):
    if x < 2:
        return False
    if x % 2 == 0:
        return x == 2
    for i in range(3, isqrt(x) + 1, 2):   # chỉ thử ước lẻ tới √x
        if x % i == 0:
            return False                  # gặp ước là dừng ngay
    return True

a, b = map(int, input().split())
print(*[x for x in range(a, b + 1) if la_nguyen_to(x)])
```

</details>

<details><summary>Lời giải 3.3</summary>

Duyệt x = n+1, n+2, … cho tới khi gặp số đặc biệt. Tổng bình phương chữ số ≤ 10·81 = 810 nên kiểm tra nguyên tố rất nhanh, và số đặc biệt xuất hiện dày nên chỉ cần vài bước.

```python
def la_nguyen_to(x):
    if x < 2:
        return False
    i = 2
    while i * i <= x:
        if x % i == 0:
            return False
        i += 1
    return True

def dac_biet(x):
    return la_nguyen_to(sum(int(d) ** 2 for d in str(x)))   # tổng ≤ 10·81 = 810

n = int(input())
x = n + 1                      # số đặc biệt rất dày nên vòng lặp dừng sau vài bước
while not dac_biet(x):
    x += 1
print(x)
```

</details>

<details><summary>Lời giải 3.4</summary>

Lấy dư sau **mỗi** phép nhân: Python không tràn, nhưng tích 10^4 số sẽ có hàng chục nghìn chữ số và nhân rất chậm.

```python
a, b, c = map(int, input().split())
r = 1 % c
for i in range(a, b + 1):
    r = r * i % c          # lấy dư MỖI bước để số không phình to
print(r)
```

</details>
