#include <bits/stdc++.h>
using namespace std;

bool la_nguyen_to(int n) {
    if (n < 2)
        return false;
    for (int d = 2; d * d <= n; d++)
        if (n % d == 0)
            return false;
    return true;
}

// Thử p = 2, 3, 4, ... gặp p đầu tiên thỏa mãn thì dừng
int goldbach(int n) {
    for (int p = 2; p <= n / 2; p++)
        if (la_nguyen_to(p) && la_nguyen_to(n - p))
            return p;
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;
        cout << goldbach(n) << '\n';
    }
    return 0;
}
