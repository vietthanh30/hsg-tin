#include <bits/stdc++.h>
using namespace std;

#define ll long long

ll ucln(ll a, ll b) {
    while (b != 0) {
        ll r = a % b;
        a = b;
        b = r;
    }
    return a;
}

// Chia trước rồi mới nhân để không tràn số
ll bcnn(ll a, ll b) {
    return a / ucln(a, b) * b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        ll a, b;
        cin >> a >> b;
        cout << bcnn(a, b) << '\n';
    }
    return 0;
}
