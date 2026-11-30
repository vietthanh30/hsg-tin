# Chương 7. Số học

*(Cẩm nang: CPHUONG, DSCP, KCHUSO, TIMUOC, UCLN, BCNN, KTNT, PNUMBER, TONGSLUOC, sàng trên đoạn, TSNT, PTNS, CHUSO0, UOCCP.
Bộ đề: TONGLN1 2024, UOCCHUNG 2024, TIMSO3 2022, GROBOT 2021, SNTLN 2020, TSDB 2018, DEMSO 2017, TICHDU 2016, PHUONGTRINH 2015, TAOSO 2015)*

Số học là dạng **xuất hiện nhiều nhất** ở bài 1–2 đề Hà Nội.

## 7.1. Kiểm tra số chính phương – đếm số chính phương ≤ n

```cpp
#include <bits/stdc++.h>
using namespace std;
long long isqrt(long long x) {               // floor(sqrt(x)) chính xác
    long long r = sqrtl((long double)x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}
bool isSquare(long long x) { long long r = isqrt(x); return r * r == x; }
int main() {
    cout << isSquare(1000000000000000000LL) << " " << isqrt(1000000000000LL) << "\n";
    // số chính phương trong [L, R]: isqrt(R) - isqrt(L - 1)
}
```

## 7.2. Cộng, nhân lấy dư (KCHUSO – k chữ số cuối)

`(a + b) mod m = ((a mod m) + (b mod m)) mod m`, `(a · b) mod m = ((a mod m)·(b mod m)) mod m`.
k chữ số cuối của một số = số đó mod 10^k (in đủ k chữ số, thêm số 0 ở đầu nếu cần).

## 7.3. Liệt kê ước – O(√n)

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n = 360;
    vector<long long> d;
    for (long long i = 1; i * i <= n; i++)
        if (n % i == 0) { d.push_back(i); if (i != n / i) d.push_back(n / i); }
    sort(d.begin(), d.end());
    cout << d.size() << "\n";   // 24 ước
}
```

## 7.4. UCLN – BCNN

`gcd(a, b) = gcd(b, a mod b)`; `lcm(a, b) = a / gcd(a, b) * b` (**chia trước** để tránh tràn). C++17 có sẵn `gcd`, `lcm` trong `<numeric>`.

- **UOCCHUNG (2024):** mọi ước chung là ước của g = gcd(A, B); ước chung lớn thứ hai = g / (ước nguyên tố nhỏ nhất của g) → [lời giải](../phan-3-phan-dang-de/loi-giai/UOCCHUNG/UOCCHUNG.cpp).
- **TONGLN1 (2024):** gcd(m, n) chia hết n − m ⇒ gcd(m, n) + m ≤ n → [lời giải](../phan-3-phan-dang-de/loi-giai/TONGLN1/TONGLN1.cpp).

## 7.5. Kiểm tra nguyên tố

```cpp
#include <bits/stdc++.h>
using namespace std;
bool isPrime(long long n) {                 // cải tiến: chỉ thử 2, 3 và 6k ± 1
    if (n < 2) return false;
    if (n < 4) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (long long i = 5; i * i <= n; i += 6)
        if (n % i == 0 || n % (i + 2) == 0) return false;
    return true;
}
int main() { cout << isPrime(1000000007) << isPrime(1000000008) << "\n"; }
```

## 7.6. Sàng Eratosthenes – O(n log log n)

```cpp
#include <bits/stdc++.h>
using namespace std;
const int MX = 1000000;
bool composite[MX + 1];
int main() {
    composite[0] = composite[1] = true;
    for (int i = 2; 1LL * i * i <= MX; i++)
        if (!composite[i])
            for (int j = i * i; j <= MX; j += i) composite[j] = true;
    int cnt = 0;
    for (int i = 2; i <= MX; i++) cnt += !composite[i];
    cout << cnt << "\n";   // 78498 số nguyên tố <= 1e6
}
```

## 7.7. Sàng số lượng ước / tổng ước (TONGSLUOC, DEMSO 2017)

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n = 100000;
    vector<int> d(n + 1, 0);
    for (int i = 1; i <= n; i++)
        for (int j = i; j <= n; j += i) d[j]++;     // O(n log n)
    cout << d[360] << "\n";                       // 24
}
```

## 7.8. Sàng ước nguyên tố nhỏ nhất (SPF) – phân tích nhanh nhiều số (PTNS, GROBOT 2021)

```cpp
#include <bits/stdc++.h>
using namespace std;
const int MX = 1000000;
int spf[MX + 1];
int main() {
    for (int i = 2; i <= MX; i++) if (!spf[i])
        for (int j = i; j <= MX; j += i) if (!spf[j]) spf[j] = i;
    int x = 360;
    while (x > 1) { int p = spf[x], e = 0; while (x % p == 0) { x /= p; e++; } cout << p << "^" << e << " "; }
    cout << "\n";   // 2^3 3^2 5^1
}
```

## 7.9. Sàng trên đoạn [L, R] (R ≤ 10^12, R − L ≤ 10^6)

Sàng các số nguyên tố ≤ √R, dùng chúng gạch bội trong [L, R].

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long L = 1000000000000LL - 100, R = 1000000000000LL;
    long long lim = sqrtl(R) + 1;
    vector<bool> small(lim + 1, true);
    vector<bool> isP(R - L + 1, true);
    for (long long p = 2; p <= lim; p++) if (small[p]) {
        for (long long q = p * p; q <= lim; q += p) small[q] = false;
        for (long long q = max(p * p, (L + p - 1) / p * p); q <= R; q += p) isP[q - L] = false;
    }
    for (long long x = L; x <= R; x++) if (x >= 2 && isP[x - L]) cout << x << "\n";
}
```

## 7.10. Phân tích thừa số nguyên tố (TSNT) – O(√n)

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n = 476;
    vector<pair<long long, int>> f;
    for (long long p = 2; p * p <= n; p++)
        if (n % p == 0) { int e = 0; while (n % p == 0) { n /= p; e++; } f.push_back({p, e}); }
    if (n > 1) f.push_back({n, 1});
    for (auto [p, e] : f) cout << p << "^" << e << " ";   // 2^2 7^1 17^1
    cout << "\n";
}
```

Ứng dụng:
- **Số ước** = ∏(e_i + 1); **tổng ước** = ∏(p^(e+1) − 1)/(p − 1).
- **Phần không chính phương** (TIMSO3 2022): tích các p có số mũ lẻ.
- **Ước chính phương lớn nhất** (UOCCP): ∏ p^(2·⌊e/2⌋).
- **BCNN dưới dạng tích thừa số**: lấy số mũ lớn nhất của mỗi p.

## 7.11. Số mũ của p trong n! – công thức Legendre (CHUSO0)

e_p(n!) = ⌊n/p⌋ + ⌊n/p²⌋ + ⌊n/p³⌋ + … Số chữ số 0 tận cùng của n! = e_5(n!).

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n = 1000000000000000000LL, z = 0;
    for (long long p = 5; p <= n; p *= 5) {
        z += n / p;
        if (p > n / 5) break;          // tránh tràn số khi nhân p * 5
    }
    cout << z << "\n";
}
```

## 7.12. Euclid mở rộng – phương trình ax + by = c (PHUONGTRINH 2015)

Tìm x, y với ax + by = gcd(a, b); có nghiệm nguyên ⇔ gcd | c → [lời giải đếm nghiệm dương](../phan-3-phan-dang-de/loi-giai/PHUONGTRINH/PHUONGTRINH.cpp).

```cpp
#include <bits/stdc++.h>
using namespace std;
long long extgcd(long long a, long long b, long long &x, long long &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    long long x1, y1, g = extgcd(b, a % b, x1, y1);
    x = y1; y = x1 - (a / b) * y1;
    return g;
}
int main() {
    long long x, y, g = extgcd(30, 42, x, y);
    cout << g << " = 30*" << x << " + 42*" << y << "\n";
}
```

## 7.13. Nghịch đảo modulo (m nguyên tố) – định lý Fermat

a^(−1) ≡ a^(m−2) (mod m). Dùng lũy thừa nhanh (Chương 12). Cần khi **chia** trong phép tính mod (ví dụ DOANTOT 2024 – khi gộp hai tập, tích phải chia cho độ tốt cũ).

---

## Bài tập
| Bài | Gợi ý |
|---|---|
| TSDB (2018) | duyệt n+1, n+2, … ; tổng bình phương chữ số ≤ 810, kiểm tra nguyên tố |
| DEMSO (2017) | sàng số ước |
| SNTLN (2020) | sàng tới 10^5, xét xâu con chữ số độ dài ≤ 5 |
| TAOSO (2015) | phân tích TSNT, sort xâu theo a+b > b+a |
| TIMSO3 (2022) | phần không chính phương f, đáp án ⌊√(N/f)⌋ |
| GROBOT (2021) | chỉ cần xét d nguyên tố; đếm bằng SPF |
| TICHDU (2016) | nhân lấy dư từng bước |
