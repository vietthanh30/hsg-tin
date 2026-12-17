#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll a, b;
    cin >> a >> b;

    // a, b tới 10^9 nên tổng tới 2.10^9, vượt int: dùng long long
    cout << a + b << '\n';
    return 0;
}
