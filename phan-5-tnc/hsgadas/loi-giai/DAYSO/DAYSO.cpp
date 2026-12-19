#include <bits/stdc++.h>
using namespace std;

#define ll long long
const int N = 1e5 + 5;
int n, q;
ll s[N], b1[N], b2[N];

// Mảng hiệu d: tăng d[i] thêm x (b1 quản lí d[i], b2 quản lí d[i] * (i - 1))
void cap_nhat(int i, ll x) {
    ll y = x * (i - 1);
    for (; i <= n; i += i & -i) {
        b1[i] += x;
        b2[i] += y;
    }
}

// Tổng phần tăng thêm của các phần tử 1..i
ll tang(int i) {
    ll t1 = 0, t2 = 0;
    for (int j = i; j > 0; j -= j & -j) {
        t1 += b1[j];
        t2 += b2[j];
    }
    return t1 * i - t2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;
    for (int i = 1; i <= n; i++) {
        cin >> s[i];
        s[i] += s[i - 1];
    }

    while (q--) {
        int loai, l, r;
        cin >> loai >> l >> r;
        if (loai == 1) {
            ll x;
            cin >> x;
            cap_nhat(l, x);
            cap_nhat(r + 1, -x);
        } else
            cout << s[r] - s[l - 1] + tang(r) - tang(l - 1) << '\n';
    }
    return 0;
}
