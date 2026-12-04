#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int N = 100005;

int n;
ll p[N];
int id[N];
ll L[N], R[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    for (int i = 1; i <= n; i++) {
        ll x;
        cin >> x;
        p[i] = p[i - 1] + x;
    }

    // Nén giá trị các tổng tiền tố
    vector<ll> v(p, p + n + 1);
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());

    for (int i = 0; i <= n; i++)
        id[i] = lower_bound(v.begin(), v.end(), p[i]) - v.begin();

    // Đoạn (l, r] cân bằng khi p[l] = p[r]; đoạn chứa i khi l < i <= r
    // L[x] = số l < i có p[l] = x, R[x] = số r >= i có p[r] = x
    L[id[0]] = 1;

    for (int i = 1; i <= n; i++)
        R[id[i]]++;

    ll s = L[id[0]] * R[id[0]];

    for (int i = 1; i <= n; i++) {
        cout << s;
        if (i < n)
            cout << ' ';

        // Chuyển chỉ số i từ bên phải sang bên trái
        int x = id[i];
        s -= L[x] * R[x];
        R[x]--;
        L[x]++;
        s += L[x] * R[x];
    }

    cout << '\n';
    return 0;
}
