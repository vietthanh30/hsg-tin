// TICHDU - Tích lấy dư (HSG9 Hà Nội 2015-2016, bài 1)
// Lấy dư sau MỖI phép nhân: r < c ≤ 10^9 và i ≤ 10^4 nên r*i < 10^13, vừa long long.
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("TICHDU.INP", "r")) { freopen("TICHDU.INP", "r", stdin); freopen("TICHDU.OUT", "w", stdout); }
    long long a, b, c; cin >> a >> b >> c;
    long long r = 1 % c;
    for (long long i = a; i <= b; i++) r = r * i % c;
    cout << r << "\n";
}
