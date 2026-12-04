#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int N = 1005;

ll a[N];

int main() {
    int n, k;
    cin >> n >> k;

    ll s = 0;

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        s += a[i];
    }

    sort(a + 1, a + n + 1, greater<ll>());

    // Mỗi nhóm k sản phẩm liên tiếp được miễn phí sản phẩm rẻ nhất
    for (int i = k; i <= n; i += k)
        s -= a[i];

    cout << s << '\n';
    return 0;
}
