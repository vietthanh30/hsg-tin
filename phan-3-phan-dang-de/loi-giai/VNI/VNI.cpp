#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int N = 100005;

ll a[N], ma[N], g[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    for (int i = 1; i <= n; i++)
        cin >> a[i];

    // ma[i] = giá cao nhất từ ngày i trở đi, g[i] = tổng lãi từ ngày i trở đi
    for (int i = n; i >= 1; i--) {
        ma[i] = max(a[i], ma[i + 1]);
        g[i] = g[i + 1] + (ma[i] - a[i]);
    }

    int q;
    cin >> q;

    while (q--) {
        int t;
        cin >> t;

        cout << g[t] << '\n';
    }

    return 0;
}
