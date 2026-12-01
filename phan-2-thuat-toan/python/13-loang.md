# XIII. LOANG

> 🐍 **Bản Python** — đề bài, ví dụ và ý tưởng giải giữ nguyên theo Cẩm nang; code được viết lại bằng Python và đã chạy thử với ví dụ của đề. Code C++/Pascal gốc: [bản C++](../cpp/13-loang.md).

> Bản gốc: [thuat_toan_NQV.pdf – trang 116](../thuat_toan_NQV.pdf#page=119)

## 1. Loang bfs trên bảng

### Bài 63. MLT – Miền liên thông

Cho một bảng hình chữ nhật chia thành **M x N** ô vuông đơn vị (**M** dòng, **N** cột). Mỗi ô vuông đơn vị ghi một số **0** hoặc **1**. Một miền **0** của bảng là tập hợp các ô ghi giá trị **0** và có chung cạnh. Địa chỉ của một miền là địa chỉ (dòng, cột) của ô đầu tiên thuộc miền theo thứ tự duyệt từ trái sang phải, từ trên xuống dưới.

**Yêu cầu**: Hãy tính số miền **0** và tìm miền **0** có diện tích lớn nhất của bảng.

**Input**:
- Dòng đầu có hai số nguyên dương **M** và **N (0 < M, N ≤ 100)**.
- **M** dòng tiếp theo thể hiện ma trận kề biểu diễn đồ thị.

**Output**:
- Dòng đầu ghi số lượng miền **0.**
- Dòng thứ hai ghi diện tích của miền **0** lớn nhất.
- Dòng thứ ba ghi hai số nguyên dương **u v** là tọa độ của một ô trong một miền **0** có diện tích lớn nhất. Nếu có nhiều ô thỏa đề bài, xuất ô đầu tiên gặp được khi đi từ trái sang phải, từ trên xuống dưới. Nếu không có ô thỏa, xuất **0 0**.

**Ví dụ:**

| Input | Output |
|---|---|
| ![bảng ví dụ (các miền 0 được tô màu)](../hinh/mlt-vidu.png) | 3<br>5<br>1 2 |

*(Input dạng chữ: `4 5` / `1 0 0 0 1` / `0 1 0 0 1` / `1 0 1 1 1` / `1 0 0 0 0`)*

**Tóm tắt đề**

Cho bảng m × n gồm các ô 0 1. Tìm số lượng miền 0 và miền 0 lớn nhất.

**Giải OLPK10 2011liên thông, bảng**

mlt pc https://youtu.be/nOxSd0t-gQU

**Ý tưởng**: duyệt từng ô của bảng, tại mỗi ô (i,j) chưa được loang trước đó ta tiến hành loang từ ô (i,j). Ta dùng các số 2, 3, 4, … để đánh số hiệu cho các ô thuộc cùng 1 miền liên thông. Khi loang đến ô nào ta gán ô đó 1 giá trị là số hiệu của miền liên thông.

```
1 0 0 0 1          1 2 2 2 1
0 1 0 0 1    →     3 1 2 2 1
1 0 1 1 1          1 4 1 1 1
1 0 0 0 0          1 4 4 4 4
```

**Code Python mẫu, dùng `collections.deque` làm hàng đợi**

Loang bằng BFS (hàng đợi) chứ **không** dùng đệ quy (DFS): bảng 1000 × 1000 có miền tới 10⁶ ô, đệ quy sâu như vậy sẽ lỗi `RecursionError` trong Python.

```python
import sys, os
from collections import deque

def main():
    if os.path.exists("MLT.inp"):
        sys.stdin = open("MLT.inp", "r")
        sys.stdout = open("MLT.out", "w")
    data = sys.stdin.read().split()
    n, m = int(data[0]), int(data[1])
    # viền -1 bao quanh bảng: khỏi phải kiểm tra ô ra ngoài bảng
    a = [[-1] * (m + 2)]
    for i in range(n):
        a.append([-1] + [int(x) for x in data[2 + i * m:2 + (i + 1) * m]] + [-1])
    a.append([-1] * (m + 2))

    HUONG = ((-1, 0), (0, 1), (1, 0), (0, -1))

    def loang(x, y):                   # BFS từ ô (x, y), trả về diện tích miền
        s = 0
        q = deque([(x, y)])
        a[x][y] = 2                    # đánh dấu đã loang
        while q:
            xx, yy = q.popleft()
            s += 1
            for dx, dy in HUONG:
                u, v = xx + dx, yy + dy
                if a[u][v] == 0:
                    a[u][v] = 2
                    q.append((u, v))
        return s

    d = smax = xmax = ymax = 0
    for i in range(1, n + 1):
        for j in range(1, m + 1):
            if a[i][j] == 0:
                d += 1
                s = loang(i, j)
                if s > smax:           # dấu > : giữ miền gặp trước khi bằng nhau
                    smax, xmax, ymax = s, i, j
    print(d)
    print(smax)
    print(xmax, ymax)

main()
```

## 2. Loang bfs trạng thái

*(Mục này để trống trong bản gốc.)*
