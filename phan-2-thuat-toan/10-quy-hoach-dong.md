# Chương 10. Quy hoạch động (QHĐ)

*(Cẩm nang: BACTHANG1, LIQLIS, LINEGAME, BBAG, QBSTR, NKPALIN. Bộ đề: MUAHANG 2025, ROBOT4 2024, IMPPOS 2022, MHKM 2020, XCLN 2018)*

QHĐ thường là **bài 4–5** (bài khó) của đề Hà Nội. Quy trình 4 bước:

1. **Trạng thái:** `dp[i]` (hoặc `dp[i][j]`) nghĩa là gì? (viết ra bằng lời!)
2. **Công thức truy hồi:** `dp[i]` tính từ các trạng thái nhỏ hơn thế nào?
3. **Cơ sở:** giá trị ban đầu.
4. **Đáp án:** nằm ở đâu? Có cần truy vết không?

## 10.1. Bậc thang (BACTHANG1)

Lên n bậc, mỗi bước 1 hoặc 2 bậc. `dp[i] = dp[i−1] + dp[i−2]`.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n = 50; const long long MOD = 1000000007;
    vector<long long> dp(n + 1);
    dp[0] = 1; dp[1] = 1;
    for (int i = 2; i <= n; i++) dp[i] = (dp[i - 1] + dp[i - 2]) % MOD;
    cout << dp[n] << "\n";
}
```

## 10.2. Dãy con tăng dài nhất – LIS (LIQLIS)

**O(n²):** `dp[i] = 1 + max(dp[j])` với j < i, a[j] < a[i].
**O(n log n):** `tail[k]` = phần tử cuối nhỏ nhất của dãy con tăng độ dài k+1.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<int> a = {5, 2, 8, 6, 3, 6, 9, 7};
    // O(n^2)
    int n = a.size(); vector<int> dp(n, 1);
    for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) if (a[j] < a[i]) dp[i] = max(dp[i], dp[j] + 1);
    cout << *max_element(dp.begin(), dp.end()) << " ";
    // O(n log n): tăng nghiêm ngặt -> lower_bound; KHÔNG GIẢM -> upper_bound
    vector<int> tail;
    for (int x : a) {
        auto it = lower_bound(tail.begin(), tail.end(), x);
        if (it == tail.end()) tail.push_back(x); else *it = x;
    }
    cout << tail.size() << "\n";   // 4 4  (2 3 6 9)
}
```

**Ứng dụng LIS trong đề Hà Nội (cực hay!):** đường đi chỉ sang phải/xuống trên bảng lớn ⇒ các ô đi qua tạo dãy có **hàng không giảm, cột không giảm** ⇒ sắp theo hàng, LIS không giảm theo cột:
- **ROBOT4 (2024)** → [lời giải](../phan-3-phan-dang-de/loi-giai/ROBOT4/ROBOT4.cpp)
- **IMPPOS (THT 2022)** – thêm đếm điểm "bắt buộc" trên mọi dãy tối ưu → [lời giải](../phan-3-phan-dang-de/loi-giai/IMPPOS/IMPPOS.cpp)

## 10.3. QHĐ trên bảng (đường đi nhiều quà nhất)

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<vector<int>> a = {{1, 3, 1}, {1, 5, 1}, {4, 2, 1}};
    int m = 3, n = 3;
    vector<vector<long long>> dp(m, vector<long long>(n, 0));
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++) {
            long long best = 0;
            if (i > 0) best = max(best, dp[i - 1][j]);
            if (j > 0) best = max(best, dp[i][j - 1]);
            dp[i][j] = best + a[i][j];
        }
    cout << dp[m - 1][n - 1] << "\n";   // 12 (1+3+5+2+1)
}
```

## 10.4. QHĐ nhiều mảng / nhiều trạng thái (LINEGAME)

Trò chơi băng số: chọn dãy con, dấu xen kẽ + − + − …, tổng lớn nhất.
`plus[i]` = tổng lớn nhất khi phần tử chọn cuối mang dấu +; `minus[i]` tương tự.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<long long> a = {7, 9, 1, 4, 5, 8};
    long long P = LLONG_MIN / 2, M = 0;      // P: kết thúc bằng dấu +, M: kết thúc bằng dấu - (hoặc chưa chọn)
    for (auto x : a) {
        long long nP = max(P, M + x), nM = max(M, P - x);
        P = nP; M = nM;
    }
    cout << max(P, M) << "\n";   // 9 - 1 + 8 = 16
}
```

**MUAHANG (2025)**: QHĐ theo "tầng" sản phẩm 1..M, bỏ |i − j| bằng 2 lượt quét trái→phải và phải→trái → [lời giải](../phan-3-phan-dang-de/loi-giai/MUAHANG/MUAHANG.cpp).

## 10.5. Cái túi (BBAG, MHKM 2020)

**0/1** (mỗi đồ lấy ≤ 1 lần): duyệt w **giảm dần**. **Không giới hạn**: duyệt w **tăng dần**.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int W = 10;
    vector<int> w = {5, 4, 6, 3}, v = {10, 40, 30, 50};
    vector<long long> dp(W + 1, 0);              // dp[c] = giá trị lớn nhất với sức chứa c
    for (size_t i = 0; i < w.size(); i++)
        for (int c = W; c >= w[i]; c--)          // 0/1: giảm dần
            dp[c] = max(dp[c], dp[c - w[i]] + v[i]);
    cout << dp[W] << "\n";                       // 90
}
```

**Cái túi bị chặn** (MHKM: mỗi loại có z_i món): tách z thành các gói 1, 2, 4, …, phần dư (**tách nhị phân**) rồi làm 0/1. Độ phức tạp O(m · Σ log z_i).

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int m = 14;
    vector<array<int, 3>> items = {{9, 10, 1}, {2, 3, 3}, {2, 3, 3}, {3, 6, 4}, {5, 10, 4}};  // giá, giá trị, số lượng
    vector<long long> dp(m + 1, 0);
    for (auto [x, y, z] : items)
        for (int k = 1; z > 0; k *= 2) {
            int take = min(k, z); z -= take;
            for (int c = m; c >= take * x; c--) dp[c] = max(dp[c], dp[c - take * x] + 1LL * take * y);
        }
    cout << dp[m] << "\n";   // 28
}
```

> MHKM còn yêu cầu **truy vết** số lượng mỗi loại với ưu tiên "chỉ số nhỏ nhiều nhất": lưu `dp[i][c]` theo từng loại (làm QHĐ từ loại n về 1), rồi đi từ loại 1, chọn số lượng lớn nhất vẫn đạt tối ưu.

## 10.6. Xâu con chung dài nhất – LCS (QBSTR)

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    string a = "ABCBDAB", b = "BDCABA";
    int n = a.size(), m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dp[i][j] = (a[i - 1] == b[j - 1]) ? dp[i - 1][j - 1] + 1 : max(dp[i - 1][j], dp[i][j - 1]);
    cout << dp[n][m] << "\n";   // 4
}
```

**Biến thể – xâu con chung LIÊN TIẾP** (XCLN 2018): `f[i][j] = f[i−1][j−1] + 1` nếu bằng nhau, ngược lại 0 → [lời giải](../phan-3-phan-dang-de/loi-giai/XCLN/XCLN.cpp).

## 10.7. Xâu đối xứng (NKPALIN)

Số ký tự ít nhất cần xóa để thành xâu đối xứng = n − LCS(s, đảo(s)). Hoặc `dp[l][r]` trên đoạn:

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    string s = "abcbda";
    int n = s.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));   // dp[l][r] = độ dài xâu con đối xứng dài nhất trong s[l..r]
    for (int l = n - 1; l >= 0; l--) {
        dp[l][l] = 1;
        for (int r = l + 1; r < n; r++)
            dp[l][r] = (s[l] == s[r]) ? dp[l + 1][r - 1] + 2 : max(dp[l + 1][r], dp[l][r - 1]);
    }
    cout << dp[0][n - 1] << "\n";   // 5 (abcba)
}
```

---

## Bài tập
| Bài | Trạng thái gợi ý |
|---|---|
| BACTHANG1 | dp[i] số cách lên bậc i (có bậc hỏng → dp = 0) |
| LIQLIS | LIS O(n log n) |
| MUAHANG (2025) | dp[i] = thời gian nhỏ nhất mua xong sản phẩm A[i] tại quầy i |
| ROBOT4 (2024), IMPPOS (2022) | quy về LIS |
| MHKM (2020) | cái túi bị chặn + truy vết |
| XCLN (2018) | xâu chung liên tiếp |
