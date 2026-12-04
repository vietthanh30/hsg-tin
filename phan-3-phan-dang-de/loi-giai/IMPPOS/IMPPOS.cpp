#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int N = 100005;

int k;
pair<ll, ll> q[N];
int f[N], g[N], tmp[N], dem[N];

// kq[i] = độ dài dãy con không giảm dài nhất của y kết thúc tại i
void lis(vector<ll> &y, int kq[]) {
    vector<ll> b;

    for (int i = 0; i < (int)y.size(); i++) {
        int p = upper_bound(b.begin(), b.end(), y[i]) - b.begin();
        kq[i] = p + 1;

        if (p == (int)b.size())
            b.push_back(y[i]);
        else
            b[p] = y[i];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll m, n;
    cin >> m >> n >> k;

    for (int i = 0; i < k; i++)
        cin >> q[i].first >> q[i].second;

    sort(q, q + k);

    // f[i]: chuỗi quà dài nhất kết thúc ở i; g[i]: chuỗi dài nhất bắt đầu ở i
    vector<ll> y(k), ry(k);

    for (int i = 0; i < k; i++) {
        y[i] = q[i].second;
        ry[i] = -q[k - 1 - i].second;
    }

    lis(y, f);
    lis(ry, tmp);

    for (int i = 0; i < k; i++)
        g[i] = tmp[k - 1 - i];

    int L = 0;

    for (int i = 0; i < k; i++)
        L = max(L, f[i]);

    // Ô i nằm trên một đường tối ưu khi f[i] + g[i] - 1 = L
    // Ô quan trọng khi là ô duy nhất trên đường tối ưu có giá trị f đó
    for (int i = 0; i < k; i++)
        if (f[i] + g[i] - 1 == L)
            dem[f[i]]++;

    int ans = 0;

    for (int i = 0; i < k; i++)
        if (f[i] + g[i] - 1 == L && dem[f[i]] == 1)
            ans++;

    cout << ans << '\n';
    return 0;
}
