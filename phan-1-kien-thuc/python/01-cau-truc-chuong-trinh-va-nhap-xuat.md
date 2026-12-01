# Bài 1. Cấu trúc chương trình và Nhập/Xuất

## 1. Khung chương trình dùng khi đi thi

```python
import sys, os

def main():
    # Đọc/ghi file nếu có file .INP, nếu không thì dùng bàn phím/màn hình.
    if os.path.exists("TENBAI.INP"):
        sys.stdin = open("TENBAI.INP", "r")
        sys.stdout = open("TENBAI.OUT", "w")

    data = sys.stdin.read().split()   # đọc TẤT CẢ dữ liệu, tách theo dấu cách/xuống dòng
    a, b = int(data[0]), int(data[1])
    print(a + b)

main()
```

**Ghi nhớ:**

| Việc | Lưu ý |
|---|---|
| Tên file | Phải **đúng** tên đề cho: `CATHINH.PY`, `CATHINH.INP`, `CATHINH.OUT`. Sai tên là 0 điểm. |
| `os.path.exists` | Tương đương `if (fopen(...))` của C++: vừa chạy thử trên máy (gõ tay) vừa nộp bài được. |
| Đặt code trong `main()` | Biến cục bộ trong hàm được truy cập **nhanh hơn** biến toàn cục (~20–30%). |
| `sys.stdin.read().split()` | Cách đọc **an toàn nhất**: không phụ thuộc dữ liệu nằm trên một dòng hay nhiều dòng (giống `cin >>`). |
| Phiên bản Python | Hỏi trước máy chấm dùng Python mấy. Code trong tài liệu chạy được từ Python 3.8; chỗ nào cần bản mới hơn sẽ ghi chú. |

> Đề Hà Nội ghi "Vào từ thiết bị nhập chuẩn" → đọc bàn phím; ghi "đọc từ tệp X.INP" → dùng file. Khung trên làm được **cả hai**.

### Bẫy số 1 của người viết Python: `input()` đọc theo DÒNG

`cin >> a >> b` của C++ không quan tâm `a`, `b` nằm cùng dòng hay hai dòng. `input()` thì **có**:

```python
# Đề: "dòng đầu chứa hai số a b" — nhưng file test lại ghi a và b trên 2 dòng
# a, b = map(int, input().split())   # -> ValueError: not enough values to unpack
import sys
data = sys.stdin.read().split()       # luôn đúng, dù dữ liệu xuống dòng ở đâu
a, b = int(data[0]), int(data[1])
print(a + b)
```

Chỉ dùng đọc theo dòng (`input()` / `sys.stdin.readline()`) khi **thật sự** cần dòng: dòng có dấu cách (họ tên, câu văn), hoặc số lượng số trên mỗi dòng có ý nghĩa.

## 2. Các kiểu đọc dữ liệu hay gặp

### 2.1. Đọc n rồi đọc n số

```python
import sys
data = sys.stdin.buffer.read().split()   # .buffer: đọc dạng byte, nhanh hơn; int(b"12") vẫn chạy
n = int(data[0])
a = list(map(int, data[1:1 + n]))
print(sum(a))                            # số nguyên Python không tràn
```

Đọc lần lượt nhiều khối dữ liệu bằng một "con trỏ" chạy trên `data`:

```python
import sys
data = sys.stdin.read().split()
pos = 0
def next_int():
    global pos
    pos += 1
    return int(data[pos - 1])

n, m = next_int(), next_int()
a = [next_int() for _ in range(n)]
b = [next_int() for _ in range(m)]
print(sum(a), sum(b))
```

### 2.2. Đọc không biết trước số lượng (đọc tới hết file)

```python
import sys
print(sum(map(int, sys.stdin.read().split())))   # đọc tất cả, cộng lại
```

### 2.3. Đọc cả dòng có dấu cách

```python
import sys
input = sys.stdin.readline            # nhanh hơn input() gốc nhiều lần
n = int(input())
for _ in range(n):
    line = input().rstrip("\n")       # readline giữ lại ký tự xuống dòng -> phải cắt
    print(len(line))
```

> **Bẫy:** `sys.stdin.readline()` trả về xâu **có** `"\n"` ở cuối (file từ Windows còn có cả `"\r\n"`). Dùng `.rstrip("\r\n")` nếu cần giữ dấu cách cuối dòng, `.strip()` nếu không cần. Không có bẫy "getline bỏ đi" như C++, vì `int(input())` đã lấy trọn dòng chứa n.

### 2.4. Đọc từng dòng, mỗi dòng không biết có bao nhiêu số

```python
import sys
for line in sys.stdin:                # duyệt từng dòng tới hết file
    if line.strip():                  # bỏ dòng trống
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

Gọi `print` 10^5 lần đã mất cỡ 0,1–0,3 giây. Gom kết quả vào list rồi in **một lần**:

```python
import sys
def main():
    data = sys.stdin.buffer.read().split()
    q = int(data[0])
    out = []
    for i in range(1, q + 1):
        out.append(str(int(data[i]) * 2))
    sys.stdout.write("\n".join(out) + "\n")
main()
```

| Cách | 10^6 số | Ghi chú |
|---|---|---|
| `input()` từng dòng | chậm (~1 s) | chỉ dùng khi dữ liệu nhỏ |
| `sys.stdin.readline` | khá | khi cần đọc theo dòng |
| `sys.stdin.buffer.read().split()` | **nhanh nhất** (~0,2 s) | mặc định khi đi thi |
| `print` từng dòng | chậm | |
| `"\n".join(...)` + một lần `write` | **nhanh nhất** | |

---

## Bài tập

**1.1.** Nhập 3 số nguyên `a, b, c` (|a|,|b|,|c| ≤ 10^9) trên 3 dòng, in tổng. *(Python không lo tràn số, nhưng hãy đọc bằng `read().split()` để không phụ thuộc cách xuống dòng.)*

**1.2.** File `TONG.INP` chứa nhiều dòng, mỗi dòng có một số số nguyên. Ghi ra `TONG.OUT` tổng từng dòng.

**1.3.** Nhập `n` và `n` họ tên (có dấu cách). In ra họ tên dài nhất (nếu nhiều thì in người xuất hiện trước).

**1.4.** Nhập số giây `t` (t ≤ 10^9). In ra dạng `hh:mm:ss` (giờ có thể lớn hơn 99).

<details><summary>Lời giải 1.1</summary>

Python không tràn số; đọc cả input một lần nên số nằm trên 3 dòng hay 1 dòng đều được.

```python
import sys
a, b, c = map(int, sys.stdin.read().split())   # 3 dòng hay 1 dòng đều đọc được
print(a + b + c)                               # int Python không tràn
```

</details>

<details><summary>Lời giải 1.2</summary>

Duyệt `for line in fin` đọc từng dòng; `line.split()` tách số (bỏ luôn `\r`, `\n`). Dòng trống cho tổng 0.

```python
with open("TONG.INP") as fin, open("TONG.OUT", "w") as fout:
    for line in fin:                           # đọc từng dòng cho tới hết file
        fout.write(f"{sum(map(int, line.split()))}\n")
```

</details>

<details><summary>Lời giải 1.3</summary>

Đọc theo dòng bằng `readline`, chỉ cắt ký tự xuống dòng (không `strip()` hết vì sẽ mất dấu cách đầu/cuối nếu có). So sánh bằng `>` để giữ người xuất hiện trước.

```python
import sys
input = sys.stdin.readline
n = int(input())
best = ""
for _ in range(n):
    s = input().rstrip("\r\n")  # chỉ bỏ ký tự xuống dòng, giữ dấu cách trong tên
    if len(s) > len(best):      # dùng > (không phải >=) để giữ người xuất hiện trước
        best = s
print(best)
```

</details>

<details><summary>Lời giải 1.4</summary>

Giờ = t // 3600; phút = t % 3600 // 60; giây = t % 60. Định dạng `:02d` in đủ 2 chữ số (giờ lớn hơn 99 vẫn in đủ).

```python
t = int(input())
h, m, s = t // 3600, t % 3600 // 60, t % 60
print(f"{h:02d}:{m:02d}:{s:02d}")             # :02d -> ít nhất 2 chữ số, thêm 0 bên trái
```

</details>
