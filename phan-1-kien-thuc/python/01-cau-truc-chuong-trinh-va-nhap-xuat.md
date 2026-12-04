# Bài 1. Cấu trúc chương trình và Nhập/Xuất

## 1. Khung chương trình dùng khi đi thi

```python
a, b = map(int, input().split())

print(a + b)
```

**Ghi nhớ:**

| Việc | Lưu ý |
|---|---|
| Viết thẳng, không cần hàm `main` | Đọc dữ liệu → xử lý → in, mỗi khối cách nhau một dòng trống cho dễ đọc. |
| `import` | Đặt ở đầu chương trình: `from math import isqrt`, `from collections import deque`, … |
| `input()` | Đọc **một dòng**. Dòng có nhiều số: `map(int, input().split())`. |
| Tên file | Phải **đúng** tên đề cho: `CATHINH.PY`, `CATHINH.INP`, `CATHINH.OUT`. Sai tên là 0 điểm. |
| Phiên bản Python | Hỏi trước máy chấm dùng Python mấy. Code trong tài liệu chạy được từ Python 3.8; chỗ nào cần bản mới hơn sẽ ghi chú. |

### 1.1. Khi đề yêu cầu đọc/ghi file

Đề Hà Nội ghi "Vào từ thiết bị nhập chuẩn" → đọc bàn phím, dùng nguyên khung trên. Đề ghi "đọc từ tệp `X.INP`, ghi ra tệp `X.OUT`" → thêm hai dòng đổi `sys.stdin`, `sys.stdout` ở đầu chương trình, phần còn lại giữ nguyên:

```python
import sys

sys.stdin = open("TENBAI.INP")
sys.stdout = open("TENBAI.OUT", "w")

a, b = map(int, input().split())

print(a + b)
```

> Khi chạy thử trên máy, đặt tạm `#` trước hai dòng `open` để gõ dữ liệu từ bàn phím; **nhớ bỏ `#` trước khi nộp**. Các lời giải mẫu trong tài liệu này đều đọc bàn phím (giống đề "thiết bị nhập chuẩn").

### Bẫy số 1 của người viết Python: `input()` đọc theo DÒNG

`cin >> a >> b` của C++ không quan tâm `a`, `b` nằm cùng dòng hay hai dòng. `input()` thì **có**: phải đọc đúng theo cách đề xuống dòng.

```python
# Đề: "dòng 1 chứa số a, dòng 2 chứa số b" -> đọc hai lần
a = int(input())
b = int(input())

# Đề: "dòng đầu chứa hai số a b" -> đọc một lần rồi tách
# a, b = map(int, input().split())

print(a + b)
```

Khi đề không nói rõ dữ liệu nằm trên mấy dòng, đọc **tất cả** rồi tách, cách này không phụ thuộc chỗ xuống dòng:

```python
import sys

data = sys.stdin.read().split()

a = int(data[0])
b = int(data[1])

print(a + b)
```

## 2. Các kiểu đọc dữ liệu hay gặp

### 2.1. Đọc n rồi đọc n số

```python
n = int(input())
a = list(map(int, input().split()))

print(sum(a))    # số nguyên Python không tràn
```

Nếu mỗi số nằm trên **một dòng riêng**:

```python
n = int(input())
a = [int(input()) for _ in range(n)]

print(sum(a))
```

Đọc lần lượt nhiều khối dữ liệu không rõ cách xuống dòng: đọc tất cả rồi dùng một "con trỏ" chạy trên `data`:

```python
import sys

data = sys.stdin.read().split()
pos = 0

n = int(data[pos])
m = int(data[pos + 1])
pos += 2

a = [int(x) for x in data[pos:pos + n]]
pos += n

b = [int(x) for x in data[pos:pos + m]]
pos += m

print(sum(a), sum(b))
```

### 2.2. Đọc không biết trước số lượng (đọc tới hết file)

```python
import sys

# Đọc tất cả, cộng lại
print(sum(map(int, sys.stdin.read().split())))
```

### 2.3. Đọc cả dòng có dấu cách

```python
n = int(input())

for _ in range(n):
    line = input()
    print(len(line))
```

> `input()` đã tự bỏ ký tự xuống dòng ở cuối; không có bẫy "getline bỏ đi" như C++, vì `int(input())` đã lấy trọn dòng chứa n. File soạn trên Windows có thể còn `"\r"` ở cuối dòng: dùng `input().rstrip("\r")` nếu độ dài dòng quan trọng.

### 2.4. Đọc từng dòng, mỗi dòng không biết có bao nhiêu số

```python
import sys

# Duyệt từng dòng tới hết file, bỏ dòng trống
for line in sys.stdin:
    if line.strip():
        print(sum(map(int, line.split())))
```

## 3. Xuất dữ liệu có định dạng

```python
x = 3.14159
print(f"{x:.2f}")              # 3.14

h, m = 8, 5
print(f"{h:02d}:{m:02d}")      # 08:05  (bài TG - HSG 2022)

print(f"{42:05d}")             # 00042

print(1, 2, 3)                 # 1 2 3   (print tự thêm dấu cách)
print(1, 2, 3, sep="")         # 123
print("a", end="")             # không xuống dòng
print()

a = [5, 7, 9]
print(*a)                      # 5 7 9   (dấu * "trải" danh sách ra)
```

## 4. Nhập/xuất nhanh khi dữ liệu lớn (≥ 10^5 dòng)

`input()` gốc khá chậm khi phải đọc hàng trăm nghìn dòng; gọi `print` 10^5 lần cũng mất cỡ 0,1–0,3 giây. Hai thay đổi nhỏ là đủ:

```python
import sys

input = sys.stdin.readline    # đọc dòng nhanh hơn input() gốc nhiều lần

q = int(input())

res = []

for _ in range(q):
    x = int(input())
    res.append(x * 2)

# Gom kết quả rồi in một lần
print("\n".join(map(str, res)))
```

| Cách | 10^6 số | Ghi chú |
|---|---|---|
| `input()` từng dòng | chậm (~1 s) | đủ cho dữ liệu nhỏ, cách viết mặc định |
| `input = sys.stdin.readline` | khá | khi phải đọc rất nhiều dòng |
| `sys.stdin.read().split()` | **nhanh nhất** (~0,2 s) | khi có hàng triệu số |
| `print` từng dòng | chậm | |
| `"\n".join(...)` rồi `print` một lần | **nhanh nhất** | |

> Với `input = sys.stdin.readline`, xâu đọc được **còn** `"\n"` ở cuối: `int(...)` và `.split()` không bị ảnh hưởng, nhưng khi đọc xâu phải dùng `input().strip()`.

---

## Bài tập

**1.1.** Nhập 3 số nguyên `a, b, c` (|a|,|b|,|c| ≤ 10^9) trên 3 dòng, in tổng. *(Python không lo tràn số, nhưng phải đọc đúng 3 dòng.)*

**1.2.** File `TONG.INP` chứa nhiều dòng, mỗi dòng có một số số nguyên. Ghi ra `TONG.OUT` tổng từng dòng.

**1.3.** Nhập `n` và `n` họ tên (có dấu cách). In ra họ tên dài nhất (nếu nhiều thì in người xuất hiện trước).

**1.4.** Nhập số giây `t` (t ≤ 10^9). In ra dạng `hh:mm:ss` (giờ có thể lớn hơn 99).

<details><summary>Lời giải 1.1</summary>

Mỗi số nằm trên một dòng nên gọi `input()` ba lần. Số nguyên Python không tràn.

```python
a = int(input())
b = int(input())
c = int(input())

print(a + b + c)
```

</details>

<details><summary>Lời giải 1.2</summary>

Đề bắt đọc/ghi file nên đổi `sys.stdin`, `sys.stdout`. Duyệt `for line in sys.stdin` đọc từng dòng; `line.split()` tách số (bỏ luôn `\r`, `\n`). Dòng trống cho tổng 0.

```python
import sys

sys.stdin = open("TONG.INP")
sys.stdout = open("TONG.OUT", "w")

# Đọc từng dòng cho tới hết file
for line in sys.stdin:
    print(sum(map(int, line.split())))
```

</details>

<details><summary>Lời giải 1.3</summary>

`input()` đọc cả dòng kể cả dấu cách trong tên; chỉ cắt `"\r"` (file Windows), không `strip()` hết vì sẽ mất dấu cách đầu/cuối nếu có. So sánh bằng `>` để giữ người xuất hiện trước.

```python
n = int(input())

best = ""

for _ in range(n):
    s = input().rstrip("\r")

    if len(s) > len(best):
        best = s

print(best)
```

</details>

<details><summary>Lời giải 1.4</summary>

Giờ = t // 3600; phút = t % 3600 // 60; giây = t % 60. Định dạng `:02d` in đủ 2 chữ số (giờ lớn hơn 99 vẫn in đủ).

```python
t = int(input())

h = t // 3600
m = t % 3600 // 60
s = t % 60

print(f"{h:02d}:{m:02d}:{s:02d}")
```

</details>
