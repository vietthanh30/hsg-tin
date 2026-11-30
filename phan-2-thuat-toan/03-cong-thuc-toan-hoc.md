# Chương 3. Thuật toán liên quan đến công thức toán học

*(Cẩm nang: CACHDEU, TODASO, DEMBOI1, CHIAHET2, DEMBOI, CSCC, DEMCS2, TIMSO2, TONGHV, XEPHINH, XDX.
Bộ đề: CATHINH, HOAHOC, EVENPAIR, CAPSO1, CAPSO2, TBG, DRB, TONGCS1…)*

> Bài 1 của đề Hà Nội **luôn** là dạng này: dữ liệu tới 10^9 – 10^18, vòng lặp chỉ ăn 40–60% điểm, **công thức O(1)** mới được 100%.

## 3.1. Tổng dãy cách đều (CACHDEU)

Dãy a, a+d, a+2d, …, b: số số hạng `n = (b - a) / d + 1`, tổng `S = (a + b) · n / 2`.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long a = 3, b = 99, d = 4;
    long long n = (b - a) / d + 1;
    // (a+b)*n có thể tràn khi a,b ~1e9, n ~1e9 -> chia 2 trước cho thừa số chẵn
    long long S = ((a + b) % 2 == 0) ? (a + b) / 2 * n : (a + b) * (n / 2);
    cout << n << " " << S << "\n";
}
```

## 3.2. Tính tổng bằng cách chia 2 dãy (TODASO)

Ví dụ S = 1 - 2 + 3 - 4 + … ± n: tách tổng lẻ trừ tổng chẵn. Lẻ: k = (n+1)/2 số, tổng k². Chẵn: m = n/2 số, tổng m(m+1).

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n = 7;
    long long k = (n + 1) / 2, m = n / 2;
    cout << k * k - m * (m + 1) << "\n";   // 1-2+3-4+5-6+7 = 4
}
```

## 3.3. Đếm bội, đếm số chia dư, đếm trong đoạn [L, R]

- Số bội của x trong [1, n]: `n / x`.
- Số bội của x trong [L, R]: `R / x - (L - 1) / x` (L ≥ 1).
- Số k (0 ≤ k < x) chia x dư k trong [1, n]: `(n - k) / x + (k != 0 ? 1 : 0)` với n ≥ k; tổng quát: đếm y = k + t·x ≤ n với y ≥ 1.

```cpp
#include <bits/stdc++.h>
using namespace std;
long long countMod(long long n, long long x, long long k) {   // #y in [1, n], y % x == k
    if (n < k) return 0;
    long long c = (n - k) / x + 1;           // y = k, k+x, ..., (tính cả y = k)
    if (k == 0) c--;                         // bỏ y = 0
    return c;
}
int main() {
    long long L = 10, R = 100, x = 7;
    cout << R / x - (L - 1) / x << " ";                  // 13 bội của 7 trong [10, 100]
    cout << countMod(R, 7, 3) - countMod(L - 1, 7, 3) << "\n";
}
```

## 3.4. Bao hàm – loại trừ (DEMBOI: bội của 3 hoặc 5)

|A ∪ B| = |A| + |B| − |A ∩ B|. Bội của 3 hoặc 5 trong [1, n]: `n/3 + n/5 - n/15`. Với 3 tập: + |A∩B∩C| …
Tổng quát với ước a, b: giao là bội của **lcm(a, b)**.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n = 1000000000000LL;
    vector<long long> p = {2, 3, 5};
    long long cnt = 0;
    for (int mask = 1; mask < (1 << p.size()); mask++) {    // duyệt mọi tập con
        long long l = 1; int bits = 0;
        for (int i = 0; i < (int)p.size(); i++) if (mask >> i & 1) { l = lcm(l, p[i]); bits++; }
        cnt += (bits % 2 ? 1 : -1) * (n / l);
    }
    cout << cnt << "\n";   // số chia hết cho 2, 3 hoặc 5
}
```

**Đếm phần bù** (EVENPAIR 2022): "tích chẵn" = tất cả − "tích lẻ (cả hai lẻ)".

## 3.5. Chữ số cuối cùng của lũy thừa (CSCC)

Chữ số cuối của a^n lặp theo **chu kỳ ≤ 4**. Hoặc dùng lũy thừa nhanh mod 10 (xem Chương 12).

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long a = 7, n = 1000000000000LL;
    int d = a % 10;
    vector<int> cyc; int x = d;
    do { cyc.push_back(x); x = x * d % 10; } while (x != cyc[0]);   // tìm chu kỳ
    cout << (n == 0 ? 1 : cyc[(n - 1) % cyc.size()]) << "\n";      // 7^n tận cùng
}
```

## 3.6. Đếm số chữ số của dãy 1 2 3 … n (DEMCS2)

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n = 1000;
    long long total = 0, start = 1, len = 1;
    while (start <= n) {
        long long end = min(n, start * 10 - 1);
        total += (end - start + 1) * len;
        start *= 10; len++;
    }
    cout << total << "\n";   // 2893
}
```

## 3.7. Chu kỳ (TIMSO2)

Dãy sinh bởi quy tắc x_{i+1} = f(x_i) với x nhận hữu hạn giá trị → chắc chắn lặp. Lưu `first[x]` = lần đầu gặp x; khi gặp lại: chu kỳ dài `i - first[x]`, phần tử thứ n suy ra bằng chia lấy dư.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n = 1000000000000LL;     // tìm x_n với x_0 = 7, x_{i+1} = x_i^2 mod 100
    vector<int> first(100, -1), seq;
    int x = 7;
    for (int i = 0;; i++) {
        if (first[x] != -1) {
            int mu = first[x], lam = i - first[x];
            cout << (n < mu ? seq[n] : seq[mu + (n - mu) % lam]) << "\n";
            break;
        }
        first[x] = i; seq.push_back(x);
        x = x * x % 100;
    }
}
```

## 3.8. Sinh hoán vị (TONGHV)

Dùng `next_permutation` (n ≤ 10). Ví dụ: tổng mọi số tạo từ hoán vị các chữ số.

## 3.9. Tìm kiếm nhị phân giá trị (XEPHINH)

Khi công thức không đảo ngược được dễ dàng nhưng **đơn điệu**: ví dụ tìm k lớn nhất với 1 + 2 + … + k ≤ n → chặt nhị phân k (xem Chương 9).

## 3.10. Sinh số đối xứng (XDX)

Số đối xứng có d chữ số được xác định bởi ⌈d/2⌉ chữ số đầu → sinh "nửa trái" rồi lật. Có ~2·10^4 số đối xứng ≤ 10^9 thay vì duyệt 10^9 số.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long L = 1, R = 100000;
    int cnt = 0;
    for (long long half = 1; half < 100000; half++) {
        string h = to_string(half), r(h.rbegin(), h.rend());
        for (int odd = 0; odd < 2; odd++) {
            long long v = stoll(h + (odd ? r.substr(1) : r));
            if (v >= L && v <= R) cnt++;
        }
    }
    cout << cnt << "\n";   // số đối xứng trong [1, 100000]: 1098
}
```

---

## Bài tập (từ bộ đề Hà Nội)
| Bài | Ý tưởng |
|---|---|
| CATHINH (2025) | M·N − (M/K)(N/K)K² |
| HOAHOC (2024) | min(A/3, B/2) |
| TBG (2022) | T0 = ⌈Z(X−Y)/Y⌉ |
| EVENPAIR (2022) | phần bù: N(N+1)/2 − o(o+1)/2 |
| CAPSO2 (2020) | duyệt x ≤ √b, đếm y bằng công thức đoạn |
| CAPSO1 (2019) | duyệt y (y³ ≤ 10^9 → y ≤ 1000), đếm x bằng căn bậc hai |
| TONGCS1 (2020) | số nhỏ nhất có tổng chữ số s: (s mod 9) rồi s/9 chữ số 9 |
