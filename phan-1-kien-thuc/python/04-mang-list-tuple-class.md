# Bài 4. Mảng trong Python: list, tuple, class

## 1. list – "mảng" của Python

```python
n = 5
a = [0] * (n + 1)                    # n+1 phần tử 0, đánh chỉ số từ 1 cho dễ làm tiền tố
g = [[0] * 7 for _ in range(5)]      # mảng 2 chiều 5 x 7 — ĐÚNG
a.append(10)                         # thêm cuối, O(1)
print(len(a), g[4][6], a[-1])        # a[-1] là phần tử cuối

# BẪY: [[0] * 7] * 5 tạo 5 "tên gọi" cho CÙNG một hàng
sai = [[0] * 3] * 2
sai[0][0] = 9
print(sai)                           # [[9, 0, 0], [9, 0, 0]]  <- cả hai hàng đều đổi!
```

| Lưu ý | Chi tiết |
|---|---|
| Bộ nhớ | Mỗi phần tử list là một con trỏ 8 byte **cộng** đối tượng số (~28 byte; các số nhỏ −5…256 dùng chung). List 10^7 số khác nhau ≈ **350 MB** → vượt giới hạn. |
| Tiết kiệm bộ nhớ | `bytearray(n)` (mỗi phần tử 1 byte, giá trị 0..255 — mảng đánh dấu), `array('i', ...)`/`array('q', ...)` (4/8 byte mỗi số). |
| Mảng 2 chiều 5000×5000 | 25·10^6 phần tử → quá lớn cho Python. Xử lý từng hàng (bài ITABLE1) hoặc dùng mảng 1 chiều `a[i * n + j]`. |
| Truy cập ngoài mảng | Python **báo lỗi** `IndexError` (tốt hơn C++). Nhưng `a[-1]` **không** lỗi — nó là phần tử cuối, dễ gây sai âm thầm khi chỉ số bị âm. |
| Tốc độ | `a[i]` trong vòng lặp chậm; ưu tiên hàm có sẵn: `sum`, `max`, `sorted`, list comprehension. |

```python
from array import array
mark = bytearray(10**7 + 1)          # 10 MB, dùng làm mảng đánh dấu/sàng
mark[5] = 1
big = array("q", [0]) * 10**6        # 10^6 số nguyên 8 byte = 8 MB
print(mark[5], len(big))
```

### List comprehension và các thao tác hay dùng

```python
a = [3, 1, 4, 1, 5, 9, 2, 6]
b = [x * x for x in a if x % 2 == 1]     # bình phương các số lẻ: [9, 1, 1, 25, 81]
print(b, sum(a), max(a), min(a), a.count(1), a.index(4))
print(a[2:5], a[::-1], a[::2])            # cắt lát (slice): tạo list MỚI, tốn O(độ dài)
pre = [0] * (len(a) + 1)                  # mảng tiền tố
for i, x in enumerate(a):
    pre[i + 1] = pre[i] + x
from itertools import accumulate
print(pre == [0] + list(accumulate(a)))   # True — cách viết ngắn
```

## 2. tuple và sắp xếp theo nhiều khóa

`tuple` so sánh theo thứ tự từ điển — giống `pair` của C++:

```python
# (kích thước, giá trị) - bài TL: sắp xếp tranh theo kích thước
p = [(9, 2), (2, 3), (4, 5)]
p.sort()                                  # theo phần tử đầu, bằng nhau thì theo phần tử sau
for a, b in p:
    print(f"{a}:{b}", end=" ")
print()
```

## 3. Sắp xếp bản ghi: `key=` thay cho hàm so sánh

```python
ds = [("An", 9, 15), ("Binh", 9, 14), ("Chi", 10, 15)]     # (tên, điểm, tuổi)
# điểm giảm dần, bằng điểm thì tuổi tăng dần -> khóa (-điểm, tuổi)
ds.sort(key=lambda h: (-h[1], h[2]))
print(*[h[0] for h in ds])                                  # Chi Binh An
```

- `key` được tính **một lần** cho mỗi phần tử → nhanh. Đổi dấu (`-x`) để sắp giảm theo một khóa số.
- Khóa là **xâu** cần giảm dần? Không đổi dấu được → sắp **hai lần** (sort của Python là *ổn định*): sắp theo khóa phụ trước, rồi theo khóa chính.
- Thật sự cần hàm so sánh hai phần tử (ví dụ ghép số lớn nhất: so sánh `x+y` với `y+x`): dùng `functools.cmp_to_key` — chậm hơn `key` nhiều lần.

```python
from functools import cmp_to_key
nums = ["3", "30", "34", "5", "9"]
nums.sort(key=cmp_to_key(lambda x, y: -1 if x + y > y + x else (1 if x + y < y + x else 0)))
print("".join(nums))                                        # 9534330
```

### Gom nhóm dữ liệu: class gọn với `__slots__`

```python
class HocSinh:
    __slots__ = ("ten", "diem", "tuoi")       # tiết kiệm bộ nhớ, truy cập nhanh hơn
    def __init__(self, ten, diem, tuoi):
        self.ten, self.diem, self.tuoi = ten, diem, tuoi

ds = [HocSinh("An", 9, 15), HocSinh("Binh", 9, 14), HocSinh("Chi", 10, 15)]
ds.sort(key=lambda h: (-h.diem, h.tuoi))
print(*[h.ten for h in ds])                   # Chi Binh An
```

> Khi đi thi, **tuple** thường là lựa chọn tốt nhất: nhanh, sắp xếp sẵn, ít bộ nhớ. Dùng class khi bản ghi có nhiều trường và code dài, cần đọc dễ.

## 4. Mảng 2 chiều – duyệt 4/8 hướng

```python
m, n = 3, 4
a = [[1] * n for _ in range(m)]
DIRS = ((-1, 0), (1, 0), (0, -1), (0, 1))     # thêm 4 hướng chéo nếu cần 8 hướng
i, j, s = 1, 1, 0
for dx, dy in DIRS:
    u, v = i + dx, j + dy
    if 0 <= u < m and 0 <= v < n:             # kiểm tra trong bảng (đừng để chỉ số âm!)
        s += a[u][v]
print(s)
```

Đọc bảng nhanh:

```python
import sys
data = sys.stdin.read().split()
# giả sử data = ["2", "3", "1", "2", "3", "4", "5", "6"]
if data:
    m, n = int(data[0]), int(data[1])
    vals = list(map(int, data[2:2 + m * n]))
    a = [vals[i * n:(i + 1) * n] for i in range(m)]
    print(a)
```

---

## Bài tập

**4.1. (DIEMTHUONG – HSG 2016)** Cho dãy a. Với mỗi k từ 1 đến n in max(a1..ak).

**4.2. (TANGQUA – HSG 2018)** Cho n số đôi một khác nhau, |ai| ≤ 10^5. Đếm số cặp có tổng 0. *(gợi ý: `set`, hoặc mảng đánh dấu dịch chỉ số +10^5)*

**4.3. (VOTE – HSG 2021)** Bảng N×N ký tự 'X'/'0', đếm số 'X' mỗi cột, in những cột nhiều nhất.

**4.4. (DCC – HSG 2016)** Bảng m×n các loại cây, giữ lại các cây thuộc một dãy ≥ t cây liền nhau cùng loại theo hàng hoặc cột. Đếm số cây phải di chuyển.

<details><summary>Lời giải 4.1</summary>

`accumulate(a, max)` cho đúng dãy max tiền tố. Đề DIEMTHUONG in tất cả trên **một dòng** nên dùng `print(*...)`.

```python
import sys
from itertools import accumulate
data = sys.stdin.read().split()
n = int(data[0])
a = map(int, data[1:1 + n])
print(*accumulate(a, max))     # accumulate với max = max tiền tố; in trên một dòng
```

</details>

<details><summary>Lời giải 4.2</summary>

Cho các số vào `set`, đếm x > 0 mà −x cũng có trong set (tra `in` với set là O(1)).

```python
import sys
data = sys.stdin.buffer.read().split()
n = int(data[0])
s = set(map(int, data[1:1 + n]))
print(sum(1 for x in s if x > 0 and -x in s))   # mỗi cặp (x, -x) đếm một lần ở x > 0
```

</details>

<details><summary>Lời giải 4.3</summary>

Bảng tới 25 triệu ô: vòng `for` qua từng ô mất vài giây. Mẹo: nối các ô thành một chuỗi bytes dài n·n, khi đó cột j là `bang[j::n]`; phép cắt và `.count()` đều chạy trong C. Máy mình đo khoảng 0,4 giây với N = 5000.

```python
import sys

def main():
    input = sys.stdin.buffer.readline
    n = int(input())
    hang = []
    for _ in range(n):
        o = input().split()                 # các ô của một phiếu
        h = b"".join(o)                     # thường mỗi ô 1 ký tự -> h dài đúng n
        if len(h) != n:                     # có ô không hợp lệ dài nhiều ký tự
            h = b"".join(b"X" if x == b"X" else b"0" for x in o)
        hang.append(h)
    bang = b"".join(hang)                   # n*n ký tự, ô (i, j) ở vị trí i*n + j
    # bang[j::n] = cột j (cắt bước n). Cắt và đếm đều chạy trong C: nhanh với 25 triệu ô.
    cnt = [bang[j::n].count(b"X") for j in range(n)]
    mx = max(cnt)
    ds = [j + 1 for j in range(n) if cnt[j] == mx]
    print(len(ds), mx)
    print(*ds)

main()
```

</details>

<details><summary>Lời giải 4.4</summary>

Quét từng hàng tìm các "đoạn chạy" cùng loại [j, k); đoạn nào có cây và dài ≥ t thì đánh dấu giữ lại. Làm tương tự với từng cột. Đáp số = số ô có cây mà chưa được đánh dấu. Với ví dụ của đề DCC cho 10.

```python
import sys
def main():
    data = sys.stdin.read().split()
    m, n, t = int(data[0]), int(data[1]), int(data[2])
    vals = list(map(int, data[3:3 + m * n]))
    a = [vals[i * n:(i + 1) * n] for i in range(m)]
    keep = [[False] * n for _ in range(m)]
    for i in range(m):                        # các dãy theo hàng
        j = 0
        while j < n:
            k = j
            while k < n and a[i][k] == a[i][j]:   # [j, k) cùng loại
                k += 1
            if a[i][j] != 0 and k - j >= t:
                for c in range(j, k):
                    keep[i][c] = True
            j = k
    for j in range(n):                        # các dãy theo cột
        i = 0
        while i < m:
            k = i
            while k < m and a[k][j] == a[i][j]:
                k += 1
            if a[i][j] != 0 and k - i >= t:
                for r in range(i, k):
                    keep[r][j] = True
            i = k
    print(sum(1 for i in range(m) for j in range(n) if a[i][j] and not keep[i][j]))
main()
```

</details>
