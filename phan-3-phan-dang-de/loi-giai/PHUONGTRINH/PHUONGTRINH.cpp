// PHUONGTRINH - Phương trình ax + by = c (HSG9 Hà Nội 2014-2015, bài 1)
// Dạng 2: Số học - thuật toán Euclid mở rộng, phương trình Diophantine.
// g = gcd(a, b). c không chia hết g -> 0 nghiệm. Chia hết: a'x + b'y = c' với gcd(a', b') = 1.
// x ≡ c' * a'^(-1) (mod b'). Gọi x0 là nghiệm dương nhỏ nhất (1..b'), các nghiệm x = x0 + t*b'.
// Cần y > 0 <=> a'x < c'. Đếm số t >= 0 thỏa a'(x0 + t b') < c'.
// Duyệt x từ 1 tới c/a chỉ ăn subtask nhỏ (c/a có thể tới 1e9).
#include <bits/stdc++.h>
using namespace std;
long long extgcd(long long a, long long b, long long &x, long long &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    long long x1, y1, g = extgcd(b, a % b, x1, y1);
    x = y1; y = x1 - (a / b) * y1;
    return g;
}
int main() {
    if (fopen("PHUONGTRINH.INP", "r")) { freopen("PHUONGTRINH.INP", "r", stdin); freopen("PHUONGTRINH.OUT", "w", stdout); }
    long long a, b, c; cin >> a >> b >> c;
    long long g = gcd(a, b);
    if (c % g != 0) { cout << 0 << "\n"; return 0; }
    a /= g; b /= g; c /= g;
    long long inv, tmp;
    extgcd(a % b, b, inv, tmp);                 // a*inv ≡ 1 (mod b)  (b = 1 vẫn đúng)
    long long x0 = ((c % b) * (((inv % b) + b) % b)) % b;
    if (x0 == 0) x0 = b;                        // nghiệm dương nhỏ nhất
    if (a * x0 >= c) { cout << 0 << "\n"; return 0; }
    cout << (c - 1 - a * x0) / (a * b) + 1 << "\n";
}
