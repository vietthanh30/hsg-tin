// UTS - code trong đề HSG 9 TP Đà Nẵng 2022–2023 (de-goc/de-kiem-tra-01.pdf), bỏ freopen
#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ll x;
    cin >> x;
    for (ll i = 2; i * i <= x; i++) {
        if (x % i == 0) {       // i là ước nhỏ nhất (lớn hơn 1) của x
            cout << x / i;
            return 0;
        }
    }
    cout << 1;                  // x là số nguyên tố
    return 0;
}
