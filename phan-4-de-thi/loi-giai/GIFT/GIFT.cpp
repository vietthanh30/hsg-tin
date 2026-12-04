#include <bits/stdc++.h>
using namespace std;

const int V = 1000000;

int bit[V + 1];    // cây Fenwick lưu max f theo giá trị

void cap_nhat(int x, int v) {
    for (; x <= V; x += x & -x)
        bit[x] = max(bit[x], v);
}

// max f của các quà có giá trị <= x
int lay_max(int x) {
    int res = 0;

    for (; x > 0; x -= x & -x)
        res = max(res, bit[x]);

    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    int ans = 0;

    // f = 1 + max f của các quà trước có giá trị <= a - k
    for (int i = 1; i <= n; i++) {
        int a;
        cin >> a;

        int f = lay_max(a - k) + 1;

        cap_nhat(a, f);
        ans = max(ans, f);
    }

    cout << ans << '\n';
    return 0;
}
