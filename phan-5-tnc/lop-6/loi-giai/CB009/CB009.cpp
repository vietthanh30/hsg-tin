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

// Cặp (p, p + 2) với p + 2 <= n
int in_sinh_doi(int n) {
    int dem = 0;
    for (int p = 2; p + 2 <= n; p++)
        if (la_nguyen_to(p) && la_nguyen_to(p + 2)) {
            cout << p << ' ' << p + 2 << '\n';
            dem++;
        }
    return dem;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int dem = in_sinh_doi(n);
    cout << dem << '\n';
    return 0;
}
