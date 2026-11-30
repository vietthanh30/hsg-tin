# Chương 12. Chia để trị – Lũy thừa nhanh

*(Cẩm nang: POWER. Bộ đề: CSCC, KCHUSO, DOANTOT 2024 (nghịch đảo modulo))*

## 12.1. Lũy thừa nhanh a^n mod m – O(log n)

a^n = (a^(n/2))² (nhân thêm a nếu n lẻ).

```cpp
#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long n, long long m) {
    long long r = 1 % m; a %= m;
    while (n > 0) {
        if (n & 1) r = r * a % m;   // m <= ~3e9 để r*a không tràn (m <= 1e18 thì dùng __int128)
        a = a * a % m;
        n >>= 1;
    }
    return r;
}
int main() {
    cout << power(2, 1000000000000000000LL, 1000000007) << "\n";
    cout << power(7, 222, 10) << "\n";                          // chữ số cuối của 7^222: 9
    // nghịch đảo modulo nguyên tố p: a^(p-2)
    long long p = 1000000007, inv3 = power(3, p - 2, p);
    cout << 3 * inv3 % p << "\n";                               // 1
}
```

**k chữ số cuối của a^n** (KCHUSO): `power(a, n, 10^k)`, in có đủ k chữ số (thêm 0 ở đầu nếu số đủ lớn).

## 12.2. Sắp xếp trộn (merge sort) – đếm nghịch thế

Số cặp i < j có a_i > a_j, O(n log n):

```cpp
#include <bits/stdc++.h>
using namespace std;
long long cntInv(vector<int> &a, int l, int r) {          // [l, r)
    if (r - l <= 1) return 0;
    int m = (l + r) / 2;
    long long c = cntInv(a, l, m) + cntInv(a, m, r);
    vector<int> t; int i = l, j = m;
    while (i < m || j < r) {
        if (j == r || (i < m && a[i] <= a[j])) t.push_back(a[i++]);
        else { c += m - i; t.push_back(a[j++]); }          // a[i..m) đều > a[j]
    }
    copy(t.begin(), t.end(), a.begin() + l);
    return c;
}
int main() {
    vector<int> a = {3, 1, 2, 5, 4};
    cout << cntInv(a, 0, a.size()) << "\n";   // 3
}
```

## 12.3. Chặt nhị phân cũng là chia để trị
Xem Chương 9.

---

## Bài tập
1. **POWER** – a^b mod m với a, b, m ≤ 10^18 (dùng `__int128` hoặc `mulmod`).
2. Tổng 1 + a + a² + … + a^n mod m với n ≤ 10^18 (chia để trị: S(2k) = S(k)·(1 + a^k)).
3. Đếm nghịch thế n ≤ 10^5.
