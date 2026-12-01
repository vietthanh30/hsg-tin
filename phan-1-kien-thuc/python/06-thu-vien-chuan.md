# Bài 6. Thư viện chuẩn Python – "vũ khí" của người thi Python

Hàm có sẵn của Python chạy bằng C bên trong → **nhanh hơn hàng chục lần** so với tự viết vòng lặp. Dùng đúng chỗ vừa ngắn vừa tránh TLE. Bảng tương ứng với STL của C++:

| C++ | Python | Độ phức tạp | Bài trong bộ đề |
|---|---|---|---|
| `vector` | `list` | `append`, `[]`, `len`: O(1) | mọi bài |
| `sort` | `list.sort()`, `sorted()` | O(n log n) | TL, SIEUTHI, CHIANHOM |
| `lower_bound/upper_bound` | `bisect.bisect_left/bisect_right` | O(log n) | DAYDEN, TIMSO6 |
| `set` (không cần thứ tự) | `set` | O(1) trung bình | CHUDE, TANGQUA |
| `map` / `unordered_map` | `dict`, `collections.Counter`, `defaultdict` | O(1) trung bình | BONUS2, DCB, ROBOT4 |
| `queue`, `deque` | `collections.deque` | O(1) hai đầu | BANGSO1 |
| `stack` | `list` (`append`/`pop`) | O(1) | |
| `priority_queue` | `heapq` (heap **nhỏ nhất**) | O(log n) | |
| `next_permutation` | `itertools.permutations` | | HONSO |
| `set`/`multiset` có thứ tự | **không có sẵn** → xem mục 3 | | MM1, TICHNN |

## 1. sort, đảo, bỏ trùng, min/max

```python
a = [5, 1, 4, 1, 5, 9, 2]
a.sort()                              # sắp tại chỗ: 1 1 2 4 5 5 9
b = sorted(a, reverse=True)           # trả về list MỚI, giảm dần
u = sorted(set(a))                    # bỏ trùng + sắp xếp: 1 2 4 5 9
print(a, b, u)
print(max(a), sum(a), max(3, 7, 2), min(a, key=lambda x: abs(x - 3)))   # 9 27 7 2
print(a.index(max(a)))                # vị trí phần tử lớn nhất đầu tiên
```

## 2. bisect – tìm kiếm nhị phân (mảng ĐÃ sắp xếp)

- `bisect_left(a, x)` → vị trí phần tử đầu tiên **≥ x** (= `lower_bound`)
- `bisect_right(a, x)` → vị trí phần tử đầu tiên **> x** (= `upper_bound`)
- Số phần tử trong đoạn [L, R] = `bisect_right(a, R) - bisect_left(a, L)` (bài DAYDEN)

```python
from bisect import bisect_left, bisect_right, insort
a = [1, 3, 3, 5, 8]
L, R = 2, 5
print(bisect_right(a, R) - bisect_left(a, L))   # 3
x = 4                                           # phần tử lớn nhất <= x:
i = bisect_right(a, x)
if i > 0:
    print(a[i - 1])                             # 3
insort(a, 4)                                    # chèn giữ thứ tự: O(n) do dời phần tử
print(a)
```

Tìm kiếm nhị phân **theo kết quả** (TKNP giá trị) thì tự viết:

```python
def tim_min_thoa(lo, hi, ok):        # số nhỏ nhất x trong [lo, hi] mà ok(x) đúng (ok đơn điệu)
    while lo < hi:
        mid = (lo + hi) // 2
        if ok(mid):
            hi = mid
        else:
            lo = mid + 1
    return lo

print(tim_min_thoa(0, 10**18, lambda x: x * x >= 2 * 10**12))   # 1414214
```

## 3. set và "multiset"

```python
s = {5, 1, 3}
s.add(3)                       # không thêm trùng
print(len(s), min(s), max(s))  # 3 1 5   — min/max của set là O(n)!
print(3 in s)                  # True, O(1)
s.discard(7)                   # xóa nếu có (remove() thì báo lỗi nếu không có)
print(s | {7}, s & {1, 9}, s - {1})   # hợp, giao, hiệu
```

Python **không có** `set`/`multiset` **có thứ tự** (lấy phần tử nhỏ nhất, `lower_bound` trên tập đang thay đổi). Cách thay thế:

| Cần | Dùng |
|---|---|
| liên tục lấy/xóa phần tử nhỏ nhất (lớn nhất) | `heapq` (mục 5) |
| multiset: thêm, xóa, min | `heapq` + `Counter` "xóa lười" (ví dụ dưới) |
| `lower_bound` trên tập đổi liên tục, n ≤ ~10^5 | list sắp xếp + `bisect` + `insort` (chèn O(n) nhưng rất nhanh vì dời bộ nhớ bằng C) |
| dữ liệu lớn hơn | cây Fenwick (Phần 2, chương XIV) trên giá trị đã nén |

```python
import heapq
from collections import Counter
# multiset hỗ trợ: thêm, xóa một phần tử, lấy min — kỹ thuật "xóa lười"
heap, xoa = [], Counter()
for x in [2, 2, 7]:
    heapq.heappush(heap, x)
xoa[2] += 1                          # xóa MỘT số 2: chỉ ghi nhận, chưa xóa thật
def lay_min():
    while xoa[heap[0]]:              # bỏ các phần tử đã bị đánh dấu xóa ở đỉnh heap
        xoa[heap[0]] -= 1
        heapq.heappop(heap)
    return heap[0]
print(lay_min())                     # 2   (còn lại 2, 7)
```

## 4. dict, Counter, defaultdict – đếm tần suất

```python
from collections import Counter, defaultdict
a = [10**12, 5, 5, -3, 5]
cnt = Counter(a)
for v in sorted(cnt):                       # dict KHÔNG sắp theo khóa -> sorted khi cần
    print(f"{v}:{cnt[v]}", end=" ")
print()
print(cnt.most_common(1))                   # [(5, 3)] — giá trị xuất hiện nhiều nhất

d = {}
d[7] = d.get(7, 0) + 1                      # dict thường: dùng get với giá trị mặc định
g = defaultdict(list)                       # tự tạo list rỗng khi gặp khóa mới
g["a"].append(1)
print(d, dict(g))
```

> **Hash chậm với khóa là tuple dài, xâu dài**: nếu khóa là số nguyên nhỏ (≤ 10^6–10^7), dùng **list/bytearray làm mảng đếm** sẽ nhanh hơn `dict` nhiều.

## 5. deque, stack, heapq

```python
from collections import deque
import heapq
q = deque([1, 2]); q.append(3); print(q.popleft(), end=" ")   # hàng đợi: 1
st = [1, 2]; st.append(3); print(st.pop(), end=" ")            # ngăn xếp: 3
dq = deque([1]); dq.appendleft(0); print(dq[0], dq[-1], end=" ")   # 0 1

h = []
heapq.heappush(h, 3); heapq.heappush(h, 9)
print(h[0], end=" ")                    # 3  — heapq là heap NHỎ NHẤT
mx = []
for x in (3, 9):
    heapq.heappush(mx, -x)              # heap LỚN NHẤT: lưu số đối
print(-mx[0])                           # 9
```

> **Đừng** dùng `list.pop(0)` hay `list.insert(0, x)` làm hàng đợi: mỗi lần O(n) → BFS 10^6 đỉnh thành 10^12 phép. Dùng `deque`.

## 6. itertools – sinh hoán vị, tổ hợp, tích Descartes

```python
from itertools import permutations, combinations, product
print(*["".join(map(str, p)) for p in permutations([1, 2, 3])])   # 123 132 213 231 312 321
print(list(combinations("abcd", 2)))      # 6 cặp không thứ tự
print(len(list(product(range(2), repeat=4))))   # 16 = mọi xâu nhị phân độ dài 4
import math
print(math.comb(5, 2), math.perm(5, 2), math.factorial(5))   # 10 20 120
```

> `permutations([1, 1, 2])` sinh **cả hoán vị trùng nhau** (6 cái), khác `next_permutation` của C++ (3 cái). Muốn bỏ trùng: `sorted(set(permutations(...)))`.

---

## Bài tập

**6.1. (CHUDE – HSG 2020)** Đếm số giá trị khác nhau trong dãy n ≤ 10^6 số (làm 2 cách: `len(set(a))` và mảng đánh dấu `bytearray`).

**6.2. (TAMBIA – HSG 2018)** Bảng m×n số, lật một số thì mọi tấm cùng số bị lật. Được lật ≤ k lần, hỏi lật được nhiều nhất bao nhiêu tấm. *(đếm tần suất → sort giảm → cộng k giá trị đầu)*

**6.3.** Cho n số và q truy vấn x: in số phần tử ≤ x.

**6.4. (HONSO – THT 2022)** Cho 3 số nguyên, hoán vị thành hỗn số a b/c (c ≠ 0) lớn nhất. *(dùng `permutations`, so sánh bằng `Fraction` — không sợ tràn)*

<details><summary>Lời giải 6.1</summary>

Cách 1: `len(set(...))`, làm thẳng trên bytes không cần đổi ra int. Cách 2: mảng đánh dấu `bytearray` (mỗi ô 1 byte), đáp số = tổng các ô. Cả hai chạy khoảng 0,15 giây với n = 10^6.

**Cách 1:**

```python
import sys
data = sys.stdin.buffer.read().split()
n = int(data[0])
print(len(set(data[1:1 + n])))      # Cách 1: set; so sánh trên bytes, không cần đổi ra int
```

**Cách 2:**

```python
import sys
data = sys.stdin.buffer.read().split()
n = int(data[0])
seen = bytearray(10**6 + 1)         # Cách 2: mảng đánh dấu (ai ≤ 10^6), mỗi ô 1 byte
for x in map(int, data[1:1 + n]):
    seen[x] = 1
print(sum(seen))                    # số ô đã đánh dấu = số giá trị khác nhau
```

</details>

<details><summary>Lời giải 6.2</summary>

`Counter` đếm số tấm của từng giá trị, sắp giảm dần, cộng k giá trị đầu. Ví dụ của đề TAMBIA cho 13.

```python
import sys
from collections import Counter
data = sys.stdin.buffer.read().split()
m, n, k = int(data[0]), int(data[1]), int(data[2])
f = sorted(Counter(data[3:3 + m * n]).values(), reverse=True)   # đếm trên bytes, không cần int
print(sum(f[:k]))                                               # f[:k] tự cắt nếu k > len(f)
```

</details>

<details><summary>Lời giải 6.3</summary>

Sắp xếp một lần; `bisect_right(a, x)` = số phần tử ≤ x. O((n + q) log n). Input: n, dãy a, q, rồi q số x.

```python
import sys
from bisect import bisect_right
data = sys.stdin.buffer.read().split()
n = int(data[0])
a = sorted(map(int, data[1:1 + n]))
q = int(data[1 + n])
out = [bisect_right(a, int(x)) for x in data[2 + n:2 + n + q]]   # số phần tử ≤ x
print("\n".join(map(str, out)))
```

</details>

<details><summary>Lời giải 6.4</summary>

Thử các hoán vị bằng `permutations`, so sánh bằng `Fraction` — chính xác tuyệt đối, không lo tràn số hay sai số.

```python
import sys
from fractions import Fraction
from itertools import permutations
v = sorted(map(int, sys.stdin.read().split()))
best = None
for a, b, c in permutations(v):          # thứ tự từ điển, như next_permutation
    if c == 0:
        continue
    val = Fraction(a * c + b, c)         # giá trị hỗn số a b/c = (a*c + b)/c
    if best is None or val > best[0]:
        best = (val, a, b, c)
print(-1 if best is None else f"{best[1]} {best[2]} {best[3]}")
```

</details>
