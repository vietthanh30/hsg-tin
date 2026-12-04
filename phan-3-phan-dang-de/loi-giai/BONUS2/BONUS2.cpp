#include <bits/stdc++.h>
using namespace std;

#define ll long long

int moveX[] = {1, 1, -1, -1, 2, 2, -2, -2};
int moveY[] = {2, -2, 2, -2, 1, -1, 1, -1};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n;
    int k;
    cin >> n >> k;

    // Ô (x, y) được mã hóa thành (x - 1) * n + y
    vector<ll> o_thuong;              // các ô có thưởng
    vector<pair<ll, ll>> g;           // (ô đặt Mã, giá trị thưởng ăn được)

    for (int i = 0; i < k; i++) {
        ll u, v, c;
        cin >> u >> v >> c;

        o_thuong.push_back((u - 1) * n + v);

        // Từ ô thưởng, "phát" giá trị tới 8 ô mà Mã đứng đó khống chế được nó
        for (int j = 0; j < 8; j++) {
            ll x = u + moveX[j];
            ll y = v + moveY[j];

            if (x >= 1 && x <= n && y >= 1 && y <= n)
                g.push_back({(x - 1) * n + y, c});
        }
    }

    sort(o_thuong.begin(), o_thuong.end());
    sort(g.begin(), g.end());

    // Cộng dồn theo từng ô, bỏ qua ô có thưởng
    ll ans = 0;
    int i = 0;

    while (i < (int)g.size()) {
        int j = i;
        ll tong = 0;

        while (j < (int)g.size() && g[j].first == g[i].first) {
            tong += g[j].second;
            j++;
        }

        if (!binary_search(o_thuong.begin(), o_thuong.end(), g[i].first))
            ans = max(ans, tong);

        i = j;
    }

    cout << ans << '\n';
    return 0;
}
