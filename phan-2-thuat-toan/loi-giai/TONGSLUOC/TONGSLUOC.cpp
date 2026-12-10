// TONGSLUOC - tự viết (code trong sách là của bài khác)
#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int N = 1e6 + 5;

int d[N], a[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    int ma = 0;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        ma = max(ma, a[i]);
    }

    // Sàng số ước: i là ước của i, 2i, 3i, ...
    for (int i = 1; i <= ma; i++)
        for (int j = i; j <= ma; j += i)
            d[j]++;

    ll s = 0;
    for (int i = 1; i <= n; i++)
        s += d[a[i]];

    cout << s << '\n';
    return 0;
}
