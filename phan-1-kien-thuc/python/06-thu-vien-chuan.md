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

a.sort()                          # sắp tại chỗ: 1 1 2 4 5 5 9
b = sorted(a, reverse=True)       # trả về list MỚI, giảm dần
u = sorted(set(a))                # bỏ trùng + sắp xếp: 1 2 4 5 9
print(a, b, u)

print(max(a), sum(a), max(3, 7, 2), min(a, key=lambda x: abs(x - 3)))    # 9 27 7 2
print(a.index(max(a)))            # vị trí phần tử lớn nhất đầu tiên
```

## 2. bisect – tìm kiếm nhị phân (mảng ĐÃ sắp xếp)

- `bisect_left(a, x)` → vị trí phần tử đầu tiên **≥ x** (= `lower_bound`)
- `bisect_right(a, x)` → vị trí phần tử đầu tiên **> x** (= `upper_bound`)
- Số phần tử trong đoạn [L, R] = `bisect_right(a, R) - bisect_left(a, L)` (bài DAYDEN)

```python
from bisect import bisect_left, bisect_right, insort

a = [1, 3, 3, 5, 8]

# Số phần tử trong đoạn [L, R]
L, R = 2, 5
print(bisect_right(a, R) - bisect_left(a, L))    # 3

# Phần tử lớn nhất <= x
x = 4
i = bisect_right(a, x)

if i > 0:
    print(a[i - 1])    # 3

insort(a, 4)    # chèn giữ thứ tự: O(n) do dời phần tử
print(a)
```

Tìm kiếm nhị phân **theo kết quả** (TKNP giá trị) thì tự viết:

```python
# Số nhỏ nhất x trong [l, r] mà ok(x) đúng (ok đơn điệu)
def ok(x):
    return x * x >= 2 * 10**12


l, r = 0, 10**18

while l < r:
    mid = (l + r) // 2

    if ok(mid):
        r = mid
    else:
        l = mid + 1

print(l)    # 1414214
```

## 3. set và "multiset"

```python
s = {5, 1, 3}
s.add(3)                         # không thêm trùng

print(len(s), min(s), max(s))    # 3 1 5   — min/max của set là O(n)!
print(3 in s)                    # True, O(1)

s.discard(7)                     # xóa nếu có (remove() thì báo lỗi nếu không có)
print(s | {7}, s & {1, 9}, s - {1})    # hợp, giao, hiệu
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
hp = []
xoa = Counter()

for x in [2, 2, 7]:
    heapq.heappush(hp, x)

xoa[2] += 1    # xóa MỘT số 2: chỉ ghi nhận, chưa xóa thật


def lay_min():
    # Bỏ các phần tử đã bị đánh dấu xóa ở đỉnh heap
    while xoa[hp[0]] > 0:
        xoa[hp[0]] -= 1
        heapq.heappop(hp)

    return hp[0]


print(lay_min())    # 2   (còn lại 2, 7)
```

## 4. dict, Counter, defaultdict – đếm tần suất

```python
from collections import Counter, defaultdict

a = [10**12, 5, 5, -3, 5]

cnt = Counter(a)

# dict KHÔNG sắp theo khóa -> sorted khi cần
for v in sorted(cnt):
    print(f"{v}:{cnt[v]}", end=" ")

print()
print(cnt.most_common(1))    # [(5, 3)] — giá trị xuất hiện nhiều nhất

d = {}
d[7] = d.get(7, 0) + 1       # dict thường: dùng get với giá trị mặc định

g = defaultdict(list)        # tự tạo list rỗng khi gặp khóa mới
g["a"].append(1)

print(d, dict(g))
```

> **Hash chậm với khóa là tuple dài, xâu dài**: nếu khóa là số nguyên nhỏ (≤ 10^6–10^7), dùng **list/bytearray làm mảng đếm** sẽ nhanh hơn `dict` nhiều.

## 5. deque, stack, heapq

```python
import heapq
from collections import deque

q = deque([1, 2])        # hàng đợi
q.append(3)
print(q.popleft())       # 1

st = [1, 2]              # ngăn xếp
st.append(3)
print(st.pop())          # 3

dq = deque([1])
dq.appendleft(0)
print(dq[0], dq[-1])     # 0 1

h = []                   # heapq là heap NHỎ NHẤT
heapq.heappush(h, 3)
heapq.heappush(h, 9)
print(h[0])              # 3

mx = []                  # heap LỚN NHẤT: lưu số đối
for x in (3, 9):
    heapq.heappush(mx, -x)
print(-mx[0])            # 9
```

> **Đừng** dùng `list.pop(0)` hay `list.insert(0, x)` làm hàng đợi: mỗi lần O(n) → BFS 10^6 đỉnh thành 10^12 phép. Dùng `deque`.

## 6. itertools – sinh hoán vị, tổ hợp, tích Descartes

```python
from math import comb, perm, factorial
from itertools import permutations, combinations, product

print(*["".join(map(str, p)) for p in permutations([1, 2, 3])])    # 123 132 213 231 312 321
print(list(combinations("abcd", 2)))              # 6 cặp không thứ tự
print(len(list(product(range(2), repeat=4))))     # 16 = mọi xâu nhị phân độ dài 4

print(comb(5, 2), perm(5, 2), factorial(5))       # 10 20 120
```

> `permutations([1, 1, 2])` sinh **cả hoán vị trùng nhau** (6 cái), khác `next_permutation` của C++ (3 cái). Muốn bỏ trùng: `sorted(set(permutations(...)))`.

---

## Bài tập

**6.1. (CHUDE – HSG 2020)** Đếm số giá trị khác nhau trong dãy n ≤ 10^6 số (làm 2 cách: `len(set(a))` và mảng đánh dấu `bytearray`).

**6.2. (TAMBIA – HSG 2018)** Bảng m×n số, lật một số thì mọi tấm cùng số bị lật. Được lật ≤ k lần, hỏi lật được nhiều nhất bao nhiêu tấm. *(đếm tần suất → sort giảm → cộng k giá trị đầu)*

**6.3.** Cho n số và q truy vấn x: in số phần tử ≤ x.

**6.4. (HONSO – THT 2022)** Cho 3 số nguyên, hoán vị thành hỗn số a b/c (c ≠ 0) lớn nhất. *(dùng `permutations`, so sánh bằng `Fraction` — không sợ tràn)*

<details><summary>Lời giải 6.1</summary>

Cách 1: `len(set(...))`, làm thẳng trên xâu không cần đổi ra int. Cách 2: mảng đánh dấu `bytearray` (mỗi ô 1 byte), đáp số = tổng các ô. Cả hai chạy khoảng 0,15 giây với n = 10^6.

**Cách 1:**

```python
n = int(input())
a = input().split()

# Cách 1: set (so sánh trên xâu, không cần đổi ra int)
print(len(set(a)))
```

**Cách 2:**

```python
n = int(input())
a = map(int, input().split())

# Cách 2: mảng đánh dấu (ai <= 10^6), mỗi ô 1 byte
danh_dau = bytearray(10**6 + 1)

for x in a:
    danh_dau[x] = 1

print(sum(danh_dau))    # số ô đã đánh dấu = số giá trị khác nhau
```

</details>

<details><summary>Lời giải 6.2</summary>

`Counter` đếm số tấm của từng giá trị, sắp giảm dần, cộng k giá trị đầu. Ví dụ của đề TAMBIA cho 13.

```python
from collections import Counter

m, n, k = map(int, input().split())

# d[v] = số tấm bìa ghi số v
d = Counter()

for _ in range(m):
    d.update(input().split())

# Lật k giá trị có nhiều tấm nhất (f[:k] tự cắt nếu k > len(f))
f = sorted(d.values(), reverse=True)

print(sum(f[:k]))
```

</details>

<details><summary>Lời giải 6.3</summary>

Sắp xếp một lần; `bisect_right(a, x)` = số phần tử ≤ x. O((n + q) log n). Input: n, dãy a trên một dòng, q, rồi q dòng mỗi dòng một số x (nhiều dòng nên dùng `sys.stdin.readline`).

```python
import sys
from bisect import bisect_right

input = sys.stdin.readline

n = int(input())
a = sorted(map(int, input().split()))

q = int(input())

res = []

# Số phần tử <= x = vị trí phần tử đầu tiên > x
for _ in range(q):
    x = int(input())
    res.append(bisect_right(a, x))

print("\n".join(map(str, res)))
```

</details>

<details><summary>Lời giải 6.4</summary>

Thử các hoán vị bằng `permutations`, so sánh bằng `Fraction` — chính xác tuyệt đối, không lo tràn số hay sai số.

```python
from fractions import Fraction
from itertools import permutations

x = int(input())
y = int(input())
z = int(input())

v = sorted([x, y, z])

best = None
ans = -1

# Thử các hoán vị theo thứ tự từ điển, bỏ hoán vị có mẫu bằng 0
for a, b, c in permutations(v):
    if c == 0:
        continue

    gt = Fraction(a * c + b, c)

    if best is None or gt > best:
        best = gt
        ans = (a, b, c)

if best is None:
    print(-1)
else:
    print(*ans)
```

</details>
