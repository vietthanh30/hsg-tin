#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    // Tổng tới khoảng 5.10^11, vượt int: biến tổng dùng long long
    ll tong = 0;
    for (int i = 1; i <= n; i++)
        tong += i;

    cout << tong << '\n';
    return 0;
}
