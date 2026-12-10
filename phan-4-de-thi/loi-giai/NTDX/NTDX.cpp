// NTDX - code trong đề HSG 9 TP Đà Nẵng 2022–2023 (de-goc/de-kiem-tra-01.pdf), bỏ freopen
#include <bits/stdc++.h>
using namespace std;
#define ll long long

bool ktnt(ll a) {                   // Kiểm tra số nguyên tố
    if (a < 2) return false;
    if (a == 2 || a == 3) return true;
    if (a % 2 == 0 || a % 3 == 0) return false;
    for (ll j = 5; j * j <= a; j += 6)  // chỉ thử các số dạng 6k - 1, 6k + 1
        if (a % j == 0 || a % (j + 2) == 0) return false;
    return true;
}

ll dx1(ll x) {                      // 123 -> 12321 (số chữ số lẻ)
    ll y = x / 10;
    while (y > 0) { x = x * 10 + y % 10; y /= 10; }
    return x;
}

ll dx2(ll x) {                      // 123 -> 123321 (số chữ số chẵn)
    ll y = x;
    while (y > 0) { x = x * 10 + y % 10; y /= 10; }
    return x;
}

int main() {
    ll n, k, res = 0;
    cin >> n;
    for (ll i = 1; i < 100000; i++) {
        k = dx1(i);
        if (k >= n) break;
        if (k > 10 && ktnt(k)) res++;
        k = dx2(i);
        if (k < n && ktnt(k)) res++;
    }
    cout << res;
    return 0;
}
