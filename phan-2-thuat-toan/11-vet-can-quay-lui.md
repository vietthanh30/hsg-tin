# Chương 11. Vét cạn – Quay lui

*(Cẩm nang: RUTTIEN1 – RUTTIEN5. Bộ đề: dùng cho **subtask nhỏ** của hầu hết các bài; HONSO, PUZZLE, TIMSO6)*

> Vét cạn là "phao cứu sinh": luôn viết được, luôn đúng, ăn 20–50% điểm subtask nhỏ và dùng để **đối chiếu** lời giải tối ưu.

## 11.1. Vét bằng vòng for lồng nhau (RUTTIEN1)

Rút đúng S đồng từ các tờ 10, 20, 50 (mỗi loại có giới hạn số tờ): duyệt số tờ mỗi loại.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int S = 100, ways = 0;
    for (int a = 0; a * 10 <= S; a++)
        for (int b = 0; a * 10 + b * 20 <= S; b++)
            if ((S - a * 10 - b * 20) % 50 == 0) ways++;
    cout << ways << "\n";   // số cách đổi 100 thành tờ 10, 20, 50
}
```

## 11.2. Duyệt tập con bằng bitmask (n ≤ 20)

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<int> a = {3, 34, 4, 12, 5, 2};
    int n = a.size(), S = 9, cnt = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        int s = 0;
        for (int i = 0; i < n; i++) if (mask >> i & 1) s += a[i];
        if (s == S) cnt++;
    }
    cout << cnt << "\n";   // 2: {4, 5} và {3, 4, 2}
}
```

## 11.3. Quay lui – liệt kê (RUTTIEN2, RUTTIEN3)

Khuôn mẫu: chọn giá trị cho vị trí i, gọi đệ quy vị trí i+1, **trả lại trạng thái** sau khi quay về.

```cpp
#include <bits/stdc++.h>
using namespace std;
int n = 3;
vector<int> cur; vector<bool> used(n + 1, false);
void backtrack() {
    if ((int)cur.size() == n) {                        // đủ -> in một hoán vị
        for (int x : cur) cout << x;
        cout << " ";
        return;
    }
    for (int v = 1; v <= n; v++) if (!used[v]) {
        used[v] = true; cur.push_back(v);
        backtrack();
        cur.pop_back(); used[v] = false;               // trả lại trạng thái
    }
}
int main() { backtrack(); cout << "\n"; }
```

**Liệt kê cách rút tiền (RUTTIEN4):** chọn số tờ mỗi mệnh giá theo thứ tự mệnh giá không tăng để không lặp, **cắt nhánh** khi tổng vượt S.

```cpp
#include <bits/stdc++.h>
using namespace std;
vector<int> coin = {50, 20, 10, 5};
int S = 60, ways = 0;
void go(int i, int remain) {
    if (remain == 0) { ways++; return; }
    if (i == (int)coin.size()) return;
    for (int k = 0; k * coin[i] <= remain; k++) go(i + 1, remain - k * coin[i]);   // cắt nhánh
}
int main() { go(0, S); cout << ways << "\n"; }
```

## 11.4. Xếp hậu (RUTTIEN5) – nhánh cận

Đặt hậu từng hàng; đánh dấu cột, đường chéo chính (r − c), chéo phụ (r + c).

```cpp
#include <bits/stdc++.h>
using namespace std;
int n = 8, total = 0;
bool col[20], d1[40], d2[40];
void place(int r) {
    if (r == n) { total++; return; }
    for (int c = 0; c < n; c++)
        if (!col[c] && !d1[r - c + n] && !d2[r + c]) {
            col[c] = d1[r - c + n] = d2[r + c] = true;
            place(r + 1);
            col[c] = d1[r - c + n] = d2[r + c] = false;
        }
}
int main() { place(0); cout << total << "\n"; }   // 92
```

## 11.5. Vét cạn "có suy nghĩ"

Giảm không gian tìm kiếm bằng nhận xét:
- **TIMSO6 (2024):** chỉ có 511 số có chữ số tăng dần → sinh hết, thay vì duyệt tới 10^9.
- **PUZZLE (THT 2021):** 3 hình chữ nhật chỉ có 2 kiểu ghép (xếp thẳng hàng; 2 hình chồng nhau đặt cạnh hình thứ 3) × các cách xoay (2³) × thứ tự (3!) → thử hết.
- **HONSO (THT 2022):** thử 3! = 6 hoán vị.

---

## Bài tập
1. Liệt kê mọi xâu nhị phân độ dài n không có 2 bit 1 liền nhau.
2. **RUTTIEN3** – số tờ ít nhất để rút S đồng (n ≤ 20 tờ có mệnh giá bất kỳ): quay lui + cắt nhánh "số tờ hiện tại ≥ kết quả tốt nhất".
3. **PUZZLE (THT 2021)** – ghép 3 hình chữ nhật, đường chéo dài nhất. Chú ý cạnh tới 2·10^9 ⇒ bình phương tổng cạnh vượt `long long` → dùng `__int128` hoặc `unsigned long long`.
