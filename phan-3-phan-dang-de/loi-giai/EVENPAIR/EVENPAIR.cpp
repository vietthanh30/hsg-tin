#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ll n;
    cin >> n;

    ll x = n / 2;      // số chẵn
    ll y = n - x;      // số lẻ

    ll u = x * (x - 1) / 2 + x;    // a, b cùng chẵn
    ll v = x * y;                  // một số chẵn, một số lẻ

    cout << u + v << '\n';
    return 0;
}
