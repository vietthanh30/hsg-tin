#include <bits/stdc++.h>
using namespace std;

#define ll long long

// Euclid mở rộng: a * x + b * y = gcd(a, b)
ll euclid(ll a, ll b, ll &x, ll &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }

    ll x1, y1;
    ll g = euclid(b, a % b, x1, y1);

    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

int main() {
    ll a, b, c;
    cin >> a >> b >> c;

    ll g = gcd(a, b);

    if (c % g != 0) {
        cout << 0 << '\n';
        return 0;
    }

    a /= g;
    b /= g;
    c /= g;

    // inv = nghịch đảo của a theo modulo b
    ll inv, tmp;
    euclid(a % b, b, inv, tmp);
    inv = (inv % b + b) % b;

    // x0 = nghiệm dương nhỏ nhất, các nghiệm là x0 + t * b
    ll x0 = (c % b) * inv % b;

    if (x0 == 0)
        x0 = b;

    // Cần y > 0, tức a * x < c
    if (a * x0 >= c)
        cout << 0 << '\n';
    else
        cout << (c - 1 - a * x0) / (a * b) + 1 << '\n';

    return 0;
}
