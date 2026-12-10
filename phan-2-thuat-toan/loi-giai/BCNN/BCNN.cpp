// BCNN - tự viết (sách chỉ có đoạn hàm)
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll m, n;
    cin >> m >> n;

    // BCNN = m / UCLN * n (chia trước để không tràn)
    if (m == 0 || n == 0)
        cout << 0 << '\n';
    else
        cout << m / __gcd(m, n) * n << '\n';

    return 0;
}
