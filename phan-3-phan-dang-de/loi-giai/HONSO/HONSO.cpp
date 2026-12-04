#include <bits/stdc++.h>
using namespace std;

#define ll long long

// Hỗn số a b/c viết thành q + r/d với d > 0, 0 <= r < d
struct HonSo {
    ll q, r, d;
};

HonSo tao(ll a, ll b, ll c) {
    ll t = a * c + b;
    ll d = c;

    if (d < 0) {
        t = -t;
        d = -d;
    }

    ll q = t / d, r = t % d;

    // Chia trong C++ làm tròn về 0, chỉnh thành làm tròn xuống
    if (r < 0) {
        q--;
        r += d;
    }

    return {q, r, d};
}

// So sánh không cần __int128: r < d <= 10^9 nên r * d không tràn
bool lon_hon(HonSo x, HonSo y) {
    if (x.q != y.q)
        return x.q > y.q;

    return x.r * y.d > y.r * x.d;
}

int main() {
    ll v[3];
    cin >> v[0] >> v[1] >> v[2];

    sort(v, v + 3);

    bool co = false;
    ll A = 0, B = 0, C = 1;
    HonSo best;

    // Thử cả 6 hoán vị, bỏ hoán vị có mẫu bằng 0
    do {
        ll a = v[0], b = v[1], c = v[2];

        if (c == 0)
            continue;

        HonSo h = tao(a, b, c);

        if (!co || lon_hon(h, best)) {
            co = true;
            best = h;
            A = a;
            B = b;
            C = c;
        }
    } while (next_permutation(v, v + 3));

    if (!co)
        cout << -1 << '\n';
    else
        cout << A << ' ' << B << ' ' << C << '\n';

    return 0;
}
