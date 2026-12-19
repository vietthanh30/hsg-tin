#include <bits/stdc++.h>
using namespace std;

#define ll long long
const int N = 1e6 + 5;
int a[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        cin >> a[i];

    // Số mét gỗ thu được khi cưa ở độ cao h
    auto go = [&](int h) {
        ll s = 0;
        for (int i = 1; i <= n; i++)
            s += max(0, a[i] - h);
        return s;
    };

    cout << go(*min_element(a + 1, a + n + 1)) << '\n';

    // Cưa càng cao gỗ càng ít: chặt nhị phân h lớn nhất mà vẫn đủ m mét
    int l = 0, r = 1e9, ans = -1;
    while (l <= r) {
        int h = (l + r) / 2;
        if (go(h) >= m) {
            ans = h;
            l = h + 1;
        } else
            r = h - 1;
    }

    cout << ans << '\n';
    return 0;
}
