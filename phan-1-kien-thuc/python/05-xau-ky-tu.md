# Bài 5. Xâu ký tự (str)

Bài 2 của đề Hà Nội thường là bài xâu: DNA (2025), MM (2023), ARN (2022), SNTLN (2020), CX (2019)… Đây là dạng **Python mạnh nhất**: rất nhiều thao tác có sẵn và chạy bằng C bên trong.

## 1. Các thao tác cần thuộc

| Thao tác | Code | Độ phức tạp |
|---|---|---|
| độ dài | `len(s)` | O(1) |
| truy cập | `s[i]` (0 … n-1), `s[-1]` là ký tự cuối | O(1) |
| xâu con | `s[l:r]` (từ l tới r-1), `s[l:]`, `s[:r]` | O(r-l) |
| đảo | `s[::-1]` | O(n) |
| tìm | `s.find(t, start)` → vị trí hoặc `-1` | O(n·|t|) xấu nhất, thực tế nhanh |
| có chứa? | `t in s` | như trên |
| đếm không chồng nhau | `s.count(t)` | O(n) |
| thay thế | `s.replace(a, b)`, `s.replace(a, b, k)` (k lần đầu) | O(n) |
| tách / ghép | `s.split()`, `s.split(",")`, `" ".join(list_xau)` | O(n) |
| bỏ khoảng trắng 2 đầu | `s.strip()`, `s.lstrip()`, `s.rstrip()` | O(n) |
| so sánh từ điển | `s < t` | O(n) |
| số ↔ xâu | `str(x)`, `int(s)`, `int(s, 2)` (cơ số 2), `bin(x)`, `hex(x)` | |
| lặp k lần | `"ab" * 3` → `"ababab"` | O(kết quả) |
| hoa / thường | `s.upper()`, `s.lower()`, `s.title()`, `s.capitalize()` | O(n) |

### Xâu trong Python là BẤT BIẾN

`s[0] = "x"` → **lỗi**. Muốn sửa nhiều ký tự: đổi sang list, sửa, rồi ghép lại.

```python
s = "hello"
t = list(s)
t[0] = "H"
s = "".join(t)
print(s)                      # Hello
```

**Bẫy tốc độ:** nối xâu trong vòng lặp `res += c` lặp 10^6 lần có thể rất chậm (mỗi lần có thể tạo xâu mới). Luôn gom vào list rồi `"".join(...)`:

```python
parts = []
for i in range(5):
    parts.append(str(i))
print("".join(parts))         # 01234
```

## 2. Ký tự và mã ASCII

Python không có kiểu `char` riêng — ký tự là xâu độ dài 1. Dùng `ord`/`chr` để đổi qua lại với mã số:

```python
c = "7"
d = ord(c) - ord("0")                 # chữ số -> số: 7 (hoặc int(c))
up = chr(ord("a") - ord("a") + ord("A"))
print(d, up, chr(ord("a") + 2))       # 7 A c
print("5".isdigit(), "x".isalpha(), "Q".islower())   # True True False
print("q".upper())                    # Q
```

## 3. Mẫu: tách các số trong xâu (bài MM1, DNA, SNTLN)

```python
import re
s = "as00023dkrf23smk1asd23sam09aa9"
nums = [int(x) for x in re.findall(r"\d+", s)]   # mọi dãy chữ số liên tiếp
print(*nums)                                     # 23 23 1 23 9 9

# Không dùng re: thay mọi ký tự không phải chữ số bằng dấu cách rồi split
t = "".join(c if c.isdigit() else " " for c in s)
print(*map(int, t.split()))                      # 23 23 1 23 9 9
```

> Giữ nguyên dạng xâu (ví dụ `"00023"`) khi đề hỏi về **chữ số** chứ không về giá trị: bỏ `int(...)`.

## 4. Mẫu: đếm số lần xuất hiện không chồng nhau (bài ARN)

```python
s, x = "AUAUGXXAUGXGX", "AUGX"
print(s.count(x))           # 2   — count đếm KHÔNG chồng nhau, quét từ trái sang

# Đếm CÓ chồng nhau (ví dụ "AA" trong "AAAA" là 3): tự duyệt với find
def count_overlap(s, x):
    cnt, p = 0, s.find(x)
    while p != -1:
        cnt += 1
        p = s.find(x, p + 1)
    return cnt
print("AAAA".count("AA"), count_overlap("AAAA", "AA"))   # 2 3
```

## 5. Mẫu: xâu đối xứng, đảo xâu, đếm ký tự

```python
from collections import Counter
s = "abcba"
print("doi xung" if s == s[::-1] else "khong")

cnt = [0] * 26
for c in s:
    cnt[ord(c) - ord("a")] += 1               # mảng đếm chữ cái
print(*[f"{chr(97 + i)}{cnt[i]}" for i in range(26) if cnt[i]])   # a2 b2 c1

print(sorted(Counter(s).items()))             # [('a', 2), ('b', 2), ('c', 1)]
```

## 6. Mẫu: các phép quay vòng (bài TIMXAU)

```python
x, k = "ABC", 2
rot = sorted(set(x[i:] + x[:i] for i in range(len(x))))   # set bỏ trùng, sorted sắp xếp
print(rot[k - 1] if k <= len(rot) else -1)                # BCA
```

> Mẹo: mọi phép quay của `x` là các xâu con độ dài `len(x)` của `x + x`.

---

## Bài tập

**5.1.** Chuẩn hóa xâu họ tên: xóa dấu cách thừa, viết hoa chữ cái đầu mỗi từ.

**5.2. (DNA – HSG 2025)** Giải nén xâu `3A1C2A` → `AAACAA` rồi in mạch bổ sung. *Bẫy: số lần lặp có thể ≥ 10.*

**5.3. (ARN – HSG 2022)** Đếm số lần cắt được xâu X khỏi xâu S (không chồng nhau).

**5.4. (TIMXAU – HSG 2016)** Cho x và k, tìm s (xem mục 6).

**5.5.** Kiểm tra hai xâu có phải hoán vị của nhau (anagram) không.

**5.6. (BDXKT – HSG 2017)** n xâu cùng độ dài d, phép đổi chỗ ký tự thứ k của hai xâu. Tìm số phép ít nhất để một xâu trở thành xâu mẫu s. *Gợi ý: với mỗi xâu ứng viên i, mỗi vị trí k sai cần đúng 1 phép đổi với một xâu j có ký tự đúng ở vị trí k; nếu không có xâu như vậy thì i không làm được.*

<details><summary>Lời giải 5.1</summary>

`split()` tách từ và bỏ mọi dấu cách thừa; `capitalize()` viết hoa chữ đầu, chữ thường phần còn lại.

```python
line = input()
print(" ".join(w.capitalize() for w in line.split()))   # split() tự bỏ mọi dấu cách thừa
```

</details>

<details><summary>Lời giải 5.2</summary>

Biểu thức chính quy `(\d+)([ATGC])` tách từng cặp (số lần, nucleotide) — `\d+` bắt nhiều chữ số; `translate` đổi A↔T, G↔C.

```python
import re
s = input().strip()
# (\d+) bắt NHIỀU chữ số liền nhau: "11T" -> ("11", "T")
giai_nen = "".join(c * int(k) for k, c in re.findall(r"(\d+)([ATGC])", s))
print(giai_nen.translate(str.maketrans("ATGC", "TACG")))   # A<->T, G<->C
```

</details>

<details><summary>Lời giải 5.3</summary>

Tham lam: cắt lần xuất hiện sớm nhất rồi tìm tiếp. `str.count` của Python làm đúng như vậy (đếm không chồng nhau, từ trái sang).

```python
s = input().strip()
x = input().strip()
print(s.count(x))     # str.count đếm các lần xuất hiện KHÔNG chồng nhau, từ trái sang = tham lam
# Viết tay giống C++:
#   dem, p = 0, s.find(x)
#   while p != -1:
#       dem += 1
#       p = s.find(x, p + len(x))
```

</details>

<details><summary>Lời giải 5.4</summary>

Tập các phép quay của x trùng với tập các phép quay của s: `set` để bỏ trùng, `sorted` để sắp từ điển, lấy phần tử thứ k (k quá lớn thì in −1). Input: dòng 1 là k, dòng 2 là x.

```python
k = int(input())
x = input().strip()
# Các phép quay của x cũng chính là các phép quay của s.
rot = sorted(set(x[i:] + x[:i] for i in range(len(x))))   # set bỏ trùng, sorted sắp từ điển
print(rot[k - 1] if k <= len(rot) else -1)
```

</details>

<details><summary>Lời giải 5.5</summary>

`Counter` đếm số lần mỗi ký tự; hai xâu là hoán vị của nhau khi hai bộ đếm bằng nhau. Input: hai xâu trên hai dòng, in YES/NO.

```python
from collections import Counter
a, b = input().strip(), input().strip()
print("YES" if Counter(a) == Counter(b) else "NO")      # hoặc sorted(a) == sorted(b)
```

</details>

<details><summary>Lời giải 5.6</summary>

Như bản C++, nhưng đếm trước `co[k]` = số xâu có ký tự đúng ở vị trí k, nên mỗi vị trí kiểm tra O(1): tổng O(n·d).

```python
import sys
data = sys.stdin.read().split()
n = int(data[0])
s = data[1:1 + n]
t = data[1 + n]
d = len(t)
# co[k] = số xâu có ký tự đúng ở vị trí k -> tra O(1) thay vì duyệt lại n xâu
co = [sum(1 for x in s if x[k] == t[k]) for k in range(d)]
best = -1
for x in s:                       # thử xâu x làm xâu đích
    ops = 0
    for k in range(d):
        if x[k] != t[k]:
            if co[k] == 0:        # không xâu nào (khác x, vì x sai ở đây) có ký tự đúng
                break
            ops += 1
    else:                         # không break -> x làm được
        if best == -1 or ops < best:
            best = ops
print(best)
```

</details>
