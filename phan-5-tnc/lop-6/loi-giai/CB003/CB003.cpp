#include <bits/stdc++.h>
using namespace std;

// Chỉ cần thử các ước d với d * d <= n
bool la_nguyen_to(int n) {
    if (n < 2)
        return false;
    for (int d = 2; 1LL * d * d <= n; d++)
        if (n % d == 0)
            return false;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;
        if (la_nguyen_to(n))
            cout << "YES" << '\n';
        else
            cout << "NO" << '\n';
    }
    return 0;
}
