# Chương 2. Các thuật toán xử lý số lớn

*(Cẩm nang: SO, CONGSLN, NHAN, CONGNHAN. Bộ đề: KCSD 2020, MAXPRO1 2021)*

Khi số vượt `long long` (> 18 chữ số), lưu số dưới dạng **xâu** hoặc **mảng chữ số**. Quy ước dưới đây: xâu số tự nhiên, không có số 0 thừa ở đầu.

## 2.1. So sánh 2 số lớn

So độ dài trước, bằng nhau thì so từ điển.

```cpp
#include <bits/stdc++.h>
using namespace std;
// trả về -1 nếu a < b, 0 nếu bằng, 1 nếu a > b
int cmpBig(const string &a, const string &b) {
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    if (a == b) return 0;
    return a < b ? -1 : 1;
}
int main() { cout << cmpBig("999", "1000") << cmpBig("123", "123") << "\n"; }
```

## 2.2. Cộng 2 số lớn

```cpp
#include <bits/stdc++.h>
using namespace std;
string addBig(string a, string b) {
    string r;
    int i = a.size() - 1, j = b.size() - 1, carry = 0;
    while (i >= 0 || j >= 0 || carry) {
        int s = carry;
        if (i >= 0) s += a[i--] - '0';
        if (j >= 0) s += b[j--] - '0';
        r += char('0' + s % 10);
        carry = s / 10;
    }
    reverse(r.begin(), r.end());
    return r;
}
int main() { cout << addBig("99999999999999999999", "1") << "\n"; }
```

## 2.3. Trừ 2 số lớn (a ≥ b)

```cpp
#include <bits/stdc++.h>
using namespace std;
string subBig(string a, string b) {               // giả sử a >= b
    string r;
    int i = a.size() - 1, j = b.size() - 1, borrow = 0;
    while (i >= 0) {
        int d = (a[i--] - '0') - borrow - (j >= 0 ? b[j--] - '0' : 0);
        borrow = d < 0;
        if (d < 0) d += 10;
        r += char('0' + d);
    }
    while (r.size() > 1 && r.back() == '0') r.pop_back();   // bỏ số 0 ở đầu
    reverse(r.begin(), r.end());
    return r;
}
int main() { cout << subBig("1000", "1") << "\n"; }
```

## 2.4. Nhân số lớn với số nhỏ (≤ 10^9) — bài KCSD

```cpp
#include <bits/stdc++.h>
using namespace std;
string mulSmall(const string &a, long long k) {
    if (k == 0) return "0";
    string r; long long carry = 0;
    for (int i = a.size() - 1; i >= 0; i--) {
        long long cur = (a[i] - '0') * k + carry;
        r += char('0' + cur % 10);
        carry = cur / 10;
    }
    while (carry) { r += char('0' + carry % 10); carry /= 10; }
    reverse(r.begin(), r.end());
    return r;
}
int main() {
    string f = "1";
    for (int i = 2; i <= 30; i++) f = mulSmall(f, i);   // 30!
    cout << f << "\n";
}
```

## 2.5. Nhân 2 số lớn — O(|a|·|b|)

```cpp
#include <bits/stdc++.h>
using namespace std;
string mulBig(const string &a, const string &b) {
    int n = a.size(), m = b.size();
    vector<long long> c(n + m, 0);
    for (int i = n - 1; i >= 0; i--)
        for (int j = m - 1; j >= 0; j--)
            c[i + j + 1] += (a[i] - '0') * (b[j] - '0');
    for (int k = n + m - 1; k > 0; k--) { c[k - 1] += c[k] / 10; c[k] %= 10; }
    string r;
    for (auto d : c) if (!(r.empty() && d == 0)) r += char('0' + d);
    return r.empty() ? "0" : r;
}
int main() { cout << mulBig("123456789123456789", "987654321987654321") << "\n"; }
```

## 2.6. Khi chỉ "hơi" vượt long long: `__int128` và nhân lấy dư

```cpp
#include <bits/stdc++.h>
using namespace std;
// a*b mod m với a, b, m tới 1e18, không cần __int128 (nhân Ấn Độ)
long long mulmod(long long a, long long b, long long m) {
    a %= m; b %= m; long long r = 0;
    while (b) {
        if (b & 1) r = (r + a) % m;
        a = (a + a) % m; b >>= 1;
    }
    return r;
}
void print128(__int128 x) {                   // in số __int128
    if (x < 0) { cout << '-'; x = -x; }
    if (x > 9) print128(x / 10);
    cout << char('0' + (int)(x % 10));
}
int main() {
    cout << mulmod(1000000000000000000LL, 999999999999999999LL, 1000000007LL) << "\n";
    print128((__int128)1000000000000000000LL * 1000000000000000000LL); cout << "\n";
}
```

---

## Bài tập
1. **SO** – So sánh hai số nguyên lớn (có thể âm).
2. **CONGNHAN** – Cho A, B ≤ 10^1000, in A+B và A·B.
3. **KCSD (HSG 2020)** – k chữ số đầu của n! (n ≤ 1000). Lời giải: [`loi-giai/KCSD`](../phan-3-phan-dang-de/loi-giai/KCSD/KCSD.cpp).
4. **MAXPRO1 (HSG 2021)** – Tích lớn nhất của 2 trong 3 số tới 10^18, lấy dư M. Lời giải: [`loi-giai/MAXPRO1`](../phan-3-phan-dang-de/loi-giai/MAXPRO1/MAXPRO1.cpp).
5. Tính 2^n với n ≤ 10000 (in đầy đủ).
