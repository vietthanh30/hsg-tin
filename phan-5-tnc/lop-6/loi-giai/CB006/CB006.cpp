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

// Đếm các số nguyên tố từ 2 đến n
int dem_nguyen_to(int n) {
    int dem = 0;
    for (int i = 2; i <= n; i++)
        if (la_nguyen_to(i))
            dem++;
    return dem;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    cout << dem_nguyen_to(n) << '\n';
    return 0;
}
