#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll x, y, p;
    cin >> x >> y >> p;

    // Tiền thừa = tiền mẹ cho - số bút * giá một bút
    ll thua = x - y * p;

    cout << thua << '\n';
    return 0;
}
