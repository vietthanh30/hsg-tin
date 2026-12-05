// DAYDEN - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 92: code sub3
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAX = 100005;

ll n, m, q, k;
ll bat[MAX];      // Danh sach vi tri bat den
ll hoi[MAX];      // Danh sach truy van
map<ll, ll> vt;   // Map vi tri thuc -> chi so nen
ll bd[MAX * 3];   // Mang bien doi (prefix sum nen)

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> n >> m >> q >> k;

    for (ll i = 0; i < m; i++) {
        ll x;
        cin >> x;
        bat[i] = x;
        vt[max(1LL, x - k)]++;
        vt[x + k + 1]++;
    }

    for (ll i = 0; i < q; i++) {
        ll p;
        cin >> p;
        hoi[i] = p;
        vt[p]++;
    }

    ll dem = 0;
    for (auto it = vt.begin(); it != vt.end(); ++it) {
        it->second = ++dem;
    }

    for (ll i = 0; i <= dem + 2; i++) bd[i] = 0;

    for (ll i = 0; i < m; i++) {
        ll l = max(1LL, bat[i] - k);
        ll r = bat[i] + k + 1;
        ll l_idx = vt[l];
        ll r_idx = vt[r];
        bd[l_idx]++;
        bd[r_idx]--;
    }

    for (ll i = 1; i <= dem; i++) {
        bd[i] += bd[i - 1];
    }

    for (ll i = 0; i < q; i++) {
        ll p = hoi[i];
        ll idx = vt[p];
        if (bd[idx] % 2 == 1) cout << "D\n";
        else cout << "V\n";
    }

    return 0;
}
