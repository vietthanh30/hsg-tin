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

// Đếm các cặp (p, p + 2) cùng là số nguyên tố, với p + 2 <= n
int dem_sinh_doi(int n) {
    int dem = 0;
    for (int p = 2; p + 2 <= n; p++)
        if (la_nguyen_to(p) && la_nguyen_to(p + 2))
            dem++;
    return dem;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    cout << dem_sinh_doi(n) << '\n';
    return 0;
}
