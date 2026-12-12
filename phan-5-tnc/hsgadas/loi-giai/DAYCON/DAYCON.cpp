#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    // len: số phần tử liên tiếp chia hết cho k kết thúc tại vị trí đang xét
    int len = 0, ans = 0;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        if (x % k == 0)
            len++;
        else
            len = 0;
        ans = max(ans, len);
    }

    cout << ans << '\n';
    return 0;
}
