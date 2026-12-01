# Bài 7. Độ phức tạp thuật toán và chiến thuật làm bài thi (Python)

## 1. Ước lượng độ phức tạp từ giới hạn đề bài

C++ chạy khoảng 10^8 phép tính đơn giản / giây; **Python chỉ khoảng 10^7** (vòng lặp thuần, mỗi vòng vài phép tính). Hàm có sẵn (`sum`, `sorted`, `str.count`, `set`…) chạy bằng C nên nhanh gần bằng C++.

| Giới hạn n | C++ chấp nhận | Python chấp nhận (thực tế) | Thuật toán thường gặp |
|---|---|---|---|
| n ≤ 10 – 12 | O(n!), O(2^n · n) | n ≤ 9–10 với O(n!) | vét cạn hoán vị, quay lui |
| n ≤ 20 – 25 | O(2^n) | n ≤ 20 | duyệt tập con (bitmask) |
| n ≤ 100 – 500 | O(n^3) | n ≤ 150–200 | QHĐ 3 vòng, duyệt bộ ba |
| n ≤ 2000 – 5000 | O(n^2) | n ≤ 2000–3000 | QHĐ 2 chiều, duyệt mọi cặp |
| n ≤ 10^5 – 10^6 | O(n log n) hoặc O(n) | O(n log n) tới ~2·10^5 vòng lặp thuần; tới 10^6 nếu dùng hàm có sẵn | sort, TKNP, tiền tố, two pointers, dict |
| n ≤ 10^9 – 10^18 | O(1), O(log n), O(√n) | O(√n) chỉ tới n ≈ 10^12–10^13 | công thức toán, lũy thừa nhanh, duyệt ước |

**Ví dụ đọc đề DAYDEN (2025):** N ≤ 10^9 → không có mảng N phần tử; M, Q ≤ 10^5 → mỗi truy vấn O(log M) → sort + `bisect`. Python làm được thoải mái.

> **Thực tế khi thi bằng Python:** subtask lớn nhất của bài khó (n = 10^6 với O(n log n) vòng lặp thuần) **có thể không qua** dù thuật toán đúng. Chấp nhận điều đó, tập trung lấy trọn các subtask còn lại, và dùng các mẹo ở mục 2 để kéo thêm.

## 2. Viết Python cho nhanh

| Mẹo | Tại sao |
|---|---|
| Đặt toàn bộ code trong `def main(): ...` rồi gọi `main()` | biến cục bộ truy cập nhanh hơn biến toàn cục |
| Đọc một lần: `sys.stdin.buffer.read().split()` | `input()` 10^6 lần rất chậm |
| In một lần: `"\n".join(map(str, kq))` | `print` 10^6 lần rất chậm |
| Dùng hàm có sẵn thay vòng lặp: `sum`, `max`, `sorted`, `str.count`, `set`, `Counter`, `accumulate` | chạy bằng C |
| List comprehension `[f(x) for x in a]` thay `for` + `append` | nhanh hơn ~1,5–2 lần |
| Gán hàm/phương thức vào biến cục bộ trong vòng lặp nóng: `ap = res.append` | tránh tra thuộc tính mỗi vòng |
| Tránh đệ quy sâu → vòng lặp / stack | đệ quy chậm và giới hạn ~1000 tầng |
| Mảng 2 chiều lớn → mảng 1 chiều `a[i * n + j]` | ít đối tượng, ít tra cứu |
| `bytearray`/`array` cho mảng lớn kiểu số nhỏ | ít bộ nhớ, tạo nhanh |
| Lấy dư `% m` **mỗi bước** | giữ số nhỏ, phép tính nhanh |

```python
import sys
from itertools import accumulate
def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = list(map(int, data[1:1 + n]))
    pre = [0] + list(accumulate(a))          # tiền tố bằng hàm có sẵn
    q = int(data[1 + n])
    out = []
    ap = out.append
    idx = 2 + n
    for _ in range(q):
        l, r = int(data[idx]), int(data[idx + 1]); idx += 2
        ap(pre[r] - pre[l - 1])              # tổng đoạn [l, r] (đánh số từ 1)
    sys.stdout.write("\n".join(map(str, out)) + "\n")
main()
```

## 3. Subtask – "ăn điểm từng phần"

Đề Hà Nội **luôn** chia subtask, ví dụ (bài TROCHOI3 2025): 40% N < 100; 40% N < 1500; 20% không giới hạn.

**Chiến thuật:**

1. **Luôn có một lời giải vét cạn đúng** cho subtask nhỏ trước (5–15 phút). Python viết vét cạn rất nhanh (`itertools`, list comprehension).
2. Sau đó mới tối ưu cho subtask lớn.
3. Nếu chưa nghĩ ra lời giải đầy đủ: **ghép** nhiều lời giải theo điều kiện:

```python
def brute(n): return n * (n + 1) // 2     # ví dụ minh họa
def fast(n):  return n * (n + 1) // 2

def main():
    n = int(input())
    if n <= 5000:
        print(brute(n))     # chắc chắn đúng
    else:
        print(fast(n))      # tối ưu (có thể chưa hoàn hảo)
main()
```

## 4. Phân bổ thời gian 150 phút (đề 5 bài)

| Thời gian | Việc |
|---|---|
| 0 – 10' | Đọc **hết** đề, ghi dạng bài + subtask + độ khó dự kiến cho từng bài |
| 10 – 40' | Bài 1, 2 (dễ, mỗi bài 5 điểm) — làm **chắc chắn đúng 100%**, tự tạo test biên |
| 40 – 120' | Bài 3, 4, 5: mỗi bài làm subtask vét cạn trước, rồi tối ưu bài "nhìn ra" nhất |
| 120 – 150' | Kiểm tra tên file, đọc/ghi file, `//` thay `/`, test ví dụ của **tất cả** bài; chạy thử test lớn nhất để đo thời gian; KHÔNG viết code mới lớn |

## 5. Tự kiểm tra bằng "đối chiếu" (stress test)

Khi có lời giải tối ưu `fast.py` và vét cạn `brute.py`, sinh test ngẫu nhiên nhỏ và so sánh. Viết luôn bằng Python, chạy được trên cả Windows và macOS:

```python
# doi_chieu.py — chạy: python doi_chieu.py
import random, subprocess, sys

def sinh_test():
    n = random.randint(1, 8)
    a = [random.randint(-10, 10) for _ in range(n)]
    return f"{n}\n{' '.join(map(str, a))}\n"

def chay(file, inp):
    return subprocess.run([sys.executable, file], input=inp, capture_output=True,
                          text=True, timeout=10).stdout.split()

def main():
    for lan in range(1, 1001):
        inp = sinh_test()
        if chay("brute.py", inp) != chay("fast.py", inp):
            print("SAI o test", lan)
            print(inp)
            return
    print("Khop 1000 test")

if __name__ == "__main__":
    main()
```

> Project này dùng đúng kỹ thuật đó để kiểm tra các lời giải mẫu ở Phần 3.

## 6. Checklist trước khi nộp

- [ ] Tên file chương trình / input / output đúng đề (hoa/thường theo đề), đuôi `.py`.
- [ ] Đọc/ghi file đúng tên, **không** trỏ tới file của bài khác.
- [ ] Đọc dữ liệu bằng `read().split()` (không phụ thuộc cách xuống dòng), trừ khi cần đọc dòng.
- [ ] Không còn `/` ở chỗ cần chia nguyên; không dùng `math.sqrt`/`float` với số > 10^15.
- [ ] Chia/dư với số âm: đã kiểm tra Python làm tròn **xuống** đúng ý đề chưa?
- [ ] Trường hợp biên: n = 1, tất cả bằng nhau, số âm, số 0, kết quả "không tồn tại" (-1/NO).
- [ ] Không còn dòng in debug.
- [ ] In đúng định dạng: mỗi kết quả một dòng hay cùng dòng?
- [ ] Đã chạy với test lớn nhất để đo thời gian (Python chậm — **bắt buộc**).
- [ ] Không có đệ quy sâu quá vài nghìn tầng.

## 7. Các lỗi thường gặp và cách sửa

| Hiện tượng | Nguyên nhân hay gặp |
|---|---|
| Sai với test lớn | dùng `/` hoặc `float`/`math.sqrt` với số lớn |
| Sai với số âm | `//` và `%` làm tròn xuống (khác C++) |
| `ValueError: not enough values to unpack` | đọc theo dòng nhưng dữ liệu xuống dòng khác dự kiến |
| `IndentationError` | trộn dấu tab với dấu cách — cài trình soạn thảo dùng 4 dấu cách |
| Chạy quá thời gian (TLE) | vòng lặp thuần quá nhiều; `input()`/`print` từng dòng; `list.pop(0)`; nối xâu `+=` trong vòng lặp; dùng biến toàn cục |
| `RecursionError` / chương trình "chết" | đệ quy sâu; tăng `setrecursionlimit` quá cao làm tràn stack thật |
| `MemoryError` / quá bộ nhớ | list 10^7 số, bảng 2 chiều lớn → `bytearray`/`array`, xử lý từng hàng |
| 0 điểm cả bài | sai tên file; quên ghi file; in thừa chữ |

---

## Bài tập

**7.1.** Với mỗi giới hạn sau, đoán độ phức tạp cần đạt (khi viết bằng Python): (a) n ≤ 10^18; (b) n ≤ 2000; (c) n ≤ 10^6, Q ≤ 10^6; (d) n ≤ 20.

**7.2.** Viết `brute.py` cho bài TICHNN (O(n^2)) và một lời giải O(n log n) bằng Python, đối chiếu bằng `doi_chieu.py` ở mục 5. So sánh thời gian chạy với lời giải C++ ở `phan-3-phan-dang-de/loi-giai/TICHNN`.

<details><summary>Đáp án 7.1</summary>

(a) O(1)/O(log n) – công thức; O(√n) với n = 10^18 là 10^9 bước, quá chậm cả với C++; (b) O(n^2) = 4·10^6 – ổn với Python nếu vòng lặp gọn; (c) O(n + Q) hoặc O(n log n) – **phải** đọc/ghi nhanh (mục 2) và dùng hàm có sẵn tối đa, vòng lặp thuần 2·10^6 lần là vừa đủ; (d) O(2^n · n) ≈ 2·10^7 – sát giới hạn với Python, nên dùng O(2^n) hoặc cắt nhánh.
</details>

<details><summary>Lời giải 7.2</summary>

`brute.py` — vét cạn O(n²), thử mọi cặp i < j:

```python
import sys
data = sys.stdin.read().split()
n = int(data[0])
a = list(map(int, data[1:1 + n]))
best = None
for i in range(n):                       # vét cạn O(n^2): thử mọi cặp i < j
    for j in range(i + 1, n):
        if a[i] < a[j] and (best is None or a[i] * a[j] < best):
            best = a[i] * a[j]
print("NO" if best is None else best)
```

`fast.py` — O(n log n). Duyệt j từ trái sang, giữ các giá trị đã gặp trong một list luôn sắp tăng (Python không có `set` có thứ tự như C++, nên dùng `bisect`):

- aj ≥ 0: ghép với phần tử **nhỏ nhất** đã gặp (nếu nó < aj).
- aj < 0: ghép với phần tử **lớn nhất còn < aj** (tìm bằng `bisect_left`).

```python
import sys
from bisect import bisect_left, insort

def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    da_gap = []                          # các giá trị đã gặp (khác nhau), luôn sắp tăng — thay cho set<> của C++
    best = None
    for x in map(int, data[1:1 + n]):
        if da_gap:
            if x >= 0:
                y = da_gap[0]            # phần tử nhỏ nhất
                if y < x and (best is None or y * x < best):
                    best = y * x
            else:
                p = bisect_left(da_gap, x)   # da_gap[p-1] = phần tử LỚN NHẤT còn < x
                if p > 0 and (best is None or da_gap[p - 1] * x < best):
                    best = da_gap[p - 1] * x
        p = bisect_left(da_gap, x)
        if p == len(da_gap) or da_gap[p] != x:
            insort(da_gap, x)            # |ai| ≤ 10^4 nên da_gap có ≤ 20001 phần tử: chèn nhanh
    print("NO" if best is None else best)

main()
```

Đối chiếu: dùng `doi_chieu.py` ở mục 5, chỉ sửa `n = random.randint(2, 8)` vì đề cho n ≥ 2. Kết quả mong đợi: `Khop 1000 test`.

**So sánh thời gian** với n = 10^5 (máy mình đo): `fast.py` khoảng 0,1 giây, `TICHNN.cpp` vài mili giây, còn `brute.py` với n = 10^5 phải xét 5·10^9 cặp — vài giờ cũng chưa xong. Vét cạn chỉ dùng để đối chiếu trên test nhỏ.

</details>
