# Chương 5. Đoạn con: tiền tố, hậu tố, mảng hiệu, cửa sổ trượt, hai con trỏ

*(Cẩm nang: DAYCON1034, DAYVONG, TH, DOANLT, TANGDOAN. Bộ đề: TROCHOI2 2024, TL 2023, CHIAMANG 2022, VNI 2022, DCB 2021, ITABLE1 2021, BDKH 2019, DIEMTHUONG 2016, DAYDEN 2025)*

Đây là nhóm kỹ thuật **quan trọng nhất** cho bài 3–4 của đề Hà Nội.

## 5.1. Tổng tiền tố (prefix sum)

`S[0] = 0`, `S[i] = S[i-1] + a[i]` ⇒ tổng đoạn [l, r] = `S[r] - S[l-1]` trong O(1).

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n = 6; vector<long long> a = {0, 3, 5, 6, 4, 5, 1};   // a[1..n]
    vector<long long> S(n + 1, 0);
    for (int i = 1; i <= n; i++) S[i] = S[i - 1] + a[i];
    int l = 2, r = 4;
    cout << S[r] - S[l - 1] << "\n";    // 5 + 6 + 4 = 15
}
```

Tương tự: **max tiền tố** (DIEMTHUONG), **min tiền tố**, **đếm tiền tố** (số phần tử thỏa điều kiện trong đoạn).

## 5.2. Hậu tố (TH, VNI)

VNI (HSG 2022): lãi ngày i là `sufMax[i] - a[i]`, câu hỏi "bắt đầu từ ngày T" = **tổng hậu tố** từ T → [lời giải](../phan-3-phan-dang-de/loi-giai/VNI/VNI.cpp).

## 5.3. Đếm đoạn con có tổng bằng K: tiền tố + map

Đoạn (l, r] có tổng K ⇔ `S[r] - S[l] = K` ⇔ `S[l] = S[r] - K`.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<long long> a = {1, -1, 1, 2, 0};
    long long K = 0, S = 0, ans = 0;
    map<long long, long long> cnt;
    cnt[0] = 1;                              // S[0] = 0
    for (auto x : a) {
        S += x;
        ans += cnt[S - K];
        cnt[S]++;
    }
    cout << ans << "\n";                     // số đoạn có tổng 0
}
```

Mở rộng: DCB (THT 2021) – với **mỗi phần tử** đếm số đoạn tổng 0 chứa nó → [lời giải](../phan-3-phan-dang-de/loi-giai/DCB/DCB.cpp).

## 5.4. Mảng hiệu – tăng đoạn (TANGDOAN)

Q thao tác "cộng v vào mọi phần tử trong [l, r]", hỏi mảng cuối cùng: `D[l] += v; D[r+1] -= v;` rồi cộng dồn. O(n + Q) thay vì O(n·Q).

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n = 7;
    vector<long long> D(n + 2, 0);
    vector<array<long long, 3>> ops = {{2, 4, 1}, {3, 6, 1}};   // (l, r, v)
    for (auto [l, r, v] : ops) { D[l] += v; D[r + 1] -= v; }
    long long cur = 0;
    for (int i = 1; i <= n; i++) { cur += D[i]; cout << cur << " "; }   // 0 1 2 2 1 1 0
    cout << "\n";
}
```

- **DAYDEN (2025)** subtask N ≤ 10^5: mỗi lệnh đảo màu đoạn [X−K, X+K] → mảng hiệu đếm số lần đổi, lẻ thì đỏ.
- **ITABLE1 (2021)**: tăng đoạn theo **cấp số cộng** → mảng hiệu cho hệ số và hằng số → [lời giải](../phan-3-phan-dang-de/loi-giai/ITABLE1/ITABLE1.cpp).

## 5.5. Cửa sổ trượt (DAYCON1034)

Tổng mọi đoạn độ dài k: cộng phần tử mới vào, trừ phần tử rời khỏi cửa sổ.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<long long> a = {3, 5, 6, 4, 5, 1};
    int k = 3; long long s = 0, mn = LLONG_MAX;
    for (int i = 0; i < (int)a.size(); i++) {
        s += a[i];
        if (i >= k) s -= a[i - k];
        if (i >= k - 1) mn = min(mn, s);
    }
    cout << mn << "\n";   // tổng nhỏ nhất của đoạn dài 3: 10
}
```

## 5.6. Hai con trỏ

Dãy **dương**, tìm đoạn ngắn nhất có tổng ≥ m: khi tăng r, l chỉ tăng → O(n).

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<long long> a = {3, 5, 6, 4, 5, 1};
    long long m = 15, s = 0; int best = INT_MAX;
    for (int l = 0, r = 0; r < (int)a.size(); r++) {
        s += a[r];
        while (s - a[l] >= m) s -= a[l++];
        if (s >= m) best = min(best, r - l + 1);
    }
    cout << best << "\n";   // 3 (5+6+4)
}
```

## 5.7. Dãy vòng tròn (DAYVONG)

Nhân đôi mảng: `b = a + a`, đoạn vòng tròn độ dài ≤ n của a = đoạn thường của b. Ví dụ TPS (2023): cắt vòng tròn tại mỗi điểm.

## 5.8. Đoạn con tổng lớn nhất (Kadane)

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<long long> a = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    long long best = LLONG_MIN, cur = 0;
    for (auto x : a) { cur = max(x, cur + x); best = max(best, cur); }
    cout << best << "\n";   // 6
}
```

## 5.9. Biến đổi công thức để tách biến (TL – HSG 2023)

H(i, j) = (S[j] − S[i−1]) − (A[j] − A[i]) = **(S[j] − A[j]) + (A[i] − S[i−1])** → duyệt j, giữ max phần chỉ phụ thuộc i ⇒ O(n) sau khi sort → [lời giải](../phan-3-phan-dang-de/loi-giai/TL/TL.cpp).

---

## Bài tập
| Bài | Kỹ thuật |
|---|---|
| DIEMTHUONG (HSG 2016) | max tiền tố |
| BDKH (HSG 2019) | m, n ≤ 1000: duyệt từng (điểm, tác động), dấu theo tính chẵn lẻ của p − L |
| TROCHOI2 (2024) | tiền tố + chặt nhị phân độ dài (hoặc hai con trỏ không áp dụng trực tiếp — vì sao?) |
| CHIAMANG (THT 2022) | tiền tố: đoạn [l, r] cân bằng ⇔ ∃x: S[x] = S[l−1] và S[x−1] = S[r] |
| VNI, DCB, ITABLE1, TL | xem lời giải mẫu |
