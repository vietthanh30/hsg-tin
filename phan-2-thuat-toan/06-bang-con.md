# Chương 6. Bảng con: tiền tố 2 chiều, mảng hiệu 2 chiều

*(Cẩm nang: TONGBANGCON, TANGBANG, BHTHOI. Bộ đề: HVCON 2019, DUONGBANG 2017, HCN1 2022, ITABLE1 2021)*

## 6.1. Tổng tiền tố 2 chiều

`S[i][j]` = tổng hình chữ nhật (1,1)–(i,j):

```
S[i][j] = a[i][j] + S[i-1][j] + S[i][j-1] - S[i-1][j-1]
Tổng (x1,y1)-(x2,y2) = S[x2][y2] - S[x1-1][y2] - S[x2][y1-1] + S[x1-1][y1-1]
```

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int m = 3, n = 4;
    vector<vector<long long>> a = {{0,0,0,0,0},{0,1,2,3,4},{0,5,6,7,8},{0,9,10,11,12}};
    vector<vector<long long>> S(m + 1, vector<long long>(n + 1, 0));
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            S[i][j] = a[i][j] + S[i - 1][j] + S[i][j - 1] - S[i - 1][j - 1];
    auto rect = [&](int x1, int y1, int x2, int y2) {
        return S[x2][y2] - S[x1 - 1][y2] - S[x2][y1 - 1] + S[x1 - 1][y1 - 1];
    };
    cout << rect(2, 2, 3, 3) << "\n";   // 6 + 7 + 10 + 11 = 34
}
```

**Ứng dụng trong bộ đề:**
- **DUONGBANG (2017):** tổng `|a − h|` trên mọi hình chữ nhật d×r và r×d → [lời giải](../phan-3-phan-dang-de/loi-giai/DUONGBANG/DUONGBANG.cpp).
- **HVCON (2019):** đếm số ô < v trong hình vuông k×k (kết hợp chặt nhị phân) → [lời giải](../phan-3-phan-dang-de/loi-giai/HVCON/HVCON.cpp).
- **HCN1 (2022):** đếm số chữ "X" trong hình chữ nhật con; subtask N, M ≤ 50 duyệt mọi hình chữ nhật O(N²M²).

## 6.2. Mảng hiệu 2 chiều – tăng bảng con (TANGBANG)

Cộng v vào hình chữ nhật (x1,y1)–(x2,y2):

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int m = 4, n = 5;
    vector<vector<long long>> D(m + 2, vector<long long>(n + 2, 0));
    auto add = [&](int x1, int y1, int x2, int y2, long long v) {
        D[x1][y1] += v; D[x1][y2 + 1] -= v; D[x2 + 1][y1] -= v; D[x2 + 1][y2 + 1] += v;
    };
    add(1, 1, 2, 3, 5); add(2, 2, 4, 5, 1);
    for (int i = 1; i <= m; i++) {                 // cộng dồn 2 chiều
        for (int j = 1; j <= n; j++) {
            D[i][j] += D[i - 1][j] + D[i][j - 1] - D[i - 1][j - 1];
            cout << D[i][j] << " ";
        }
        cout << "\n";
    }
}
```

## 6.3. Bảng hình thoi (BHTHOI) – xoay 45°

Hình thoi tâm (i, j) bán kính r = các ô có |x − i| + |y − j| ≤ r. Đổi tọa độ `u = x + y`, `v = x − y` thì hình thoi thành **hình vuông** trên lưới (u, v) → dùng tiền tố 2D trên lưới mới (kích thước (m+n) × (m+n)).

## 6.4. Khi bảng quá lớn để lưu (ITABLE1 – 5000×5000)

Bảng `long long` 5000×5000 = 200 MB. Nếu các thao tác chỉ trên **từng hàng/cột** và truy vấn điểm, xử lý **offline**: gom thao tác và truy vấn theo hàng, mỗi hàng dùng lại một mảng 1 chiều → [lời giải](../phan-3-phan-dang-de/loi-giai/ITABLE1/ITABLE1.cpp).

---

## Bài tập
1. **TONGBANGCON** – Q truy vấn tổng hình chữ nhật con của bảng 1000×1000.
2. **TANGBANG** – Q thao tác tăng hình chữ nhật, in bảng cuối.
3. Tìm hình vuông k×k có tổng lớn nhất.
4. **HCN1 (2022)** – subtask N, M ≤ 50: duyệt mọi (x1, x2, y1, y2), dùng tiền tố đếm số "X", lấy diện tích lớn nhất khi đếm = 1. Subtask ≤ 500: cố định cặp hàng (x1, x2), mỗi cột có `c[y]` = số X trong cột y giữa hai hàng → bài toán 1 chiều "đoạn dài nhất có tổng = 1" giải bằng hai con trỏ.
