#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ll a, b, c;
    cin >> a >> b >> c;

    ll r = 1 % c;

    // Lấy dư sau mỗi phép nhân để không tràn số
    for (ll i = a; i <= b; i++)
        r = r * i % c;

    cout << r << '\n';
    return 0;
}
