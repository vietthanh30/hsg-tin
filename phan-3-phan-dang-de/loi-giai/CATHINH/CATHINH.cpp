#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ll m, n, k;
    cin >> m >> n >> k;

    ll so_hang = m / k;
    ll so_cot = n / k;
    ll dt_cat = so_hang * so_cot * k * k;
    ll dt_con = m * n - dt_cat;

    cout << dt_con << '\n';
    return 0;
}
