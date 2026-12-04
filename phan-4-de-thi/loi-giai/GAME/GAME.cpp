#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int N = 100005;

ll h[N], f[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    for (int i = 1; i <= n; i++)
        cin >> h[i];

    // f[i] = chi phí nhỏ nhất để đứng ở ô i
    f[1] = 0;

    for (int i = 2; i <= n; i++) {
        f[i] = LLONG_MAX;

        for (int j = max(1, i - k); j < i; j++)
            f[i] = min(f[i], f[j] + abs(h[i] - h[j]));
    }

    cout << f[n] << '\n';
    return 0;
}
