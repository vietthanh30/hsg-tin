#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int mx = 0;

    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;

        mx = max(mx, x);

        cout << mx;
        if (i < n)
            cout << ' ';
    }

    cout << '\n';
    return 0;
}
