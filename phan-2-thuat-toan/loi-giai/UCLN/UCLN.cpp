// UCLN - tự viết (sách chỉ có đoạn hàm)
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll m, n;
    cin >> m >> n;

    // Thuật toán Euclid
    while (n != 0) {
        ll r = m % n;
        m = n;
        n = r;
    }

    cout << m << '\n';
    return 0;
}
