#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int N = 100005;

ll x[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n, m, q, k;
    cin >> n >> m >> q >> k;

    for (int i = 0; i < m; i++)
        cin >> x[i];

    sort(x, x + m);

    // Bóng p đổi màu bởi mọi lệnh X trong đoạn [p - k, p + k]
    while (q--) {
        ll p;
        cin >> p;

        ll dem = upper_bound(x, x + m, p + k) - lower_bound(x, x + m, p - k);

        if (dem % 2 == 1)
            cout << "D\n";
        else
            cout << "V\n";
    }

    return 0;
}
