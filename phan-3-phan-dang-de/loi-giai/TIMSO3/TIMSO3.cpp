// TIMSO3 - Tìm số (Tin học trẻ bảng B, vòng sơ khảo 2021-2022, bài 2)
// Dạng 2: Số học - phân tích thừa số nguyên tố, số chính phương.
// Viết X = q^2 * f với f không có ước chính phương (f = tích các thừa số nguyên tố có
//   số mũ lẻ). X*Y chính phương <=> Y = f * k^2. Đếm k với f*k^2 <= N: k = floor(sqrt(N/f)).
// Bẫy: sqrt của số tới 1e18 bằng double có thể lệch 1 -> chỉnh lại bằng vòng while.
#include <bits/stdc++.h>
using namespace std;
long long isqrt(long long x) {
    long long r = sqrtl((long double)x);
    while (r > 0 && r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}
int main() {
    if (fopen("TIMSO3.INP", "r")) { freopen("TIMSO3.INP", "r", stdin); freopen("TIMSO3.OUT", "w", stdout); }
    long long n, x; cin >> n >> x;
    long long f = 1;
    for (long long p = 2; p * p <= x; p++) {
        int e = 0;
        while (x % p == 0) { x /= p; e++; }
        if (e % 2) f *= p;
    }
    if (x > 1) f *= x;
    cout << isqrt(n / f) << "\n";
}
