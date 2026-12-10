// FINDDIGIT - tự viết đủ điểm (code sách FINDDIGIT_sub1.cpp chỉ đủ N ≤ 10^4)
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll a, k;
    cin >> a >> k;

    // Nhảy qua từng nhóm số có cùng d chữ số: a, a+2, ..., số cuối có d chữ số cùng tính chẵn lẻ
    ll i = a, d = to_string(a).size();
    while (true) {
        ll hi = 1;
        for (int j = 0; j < d; j++)
            hi *= 10;
        hi--;
        ll cuoi = (hi - i) % 2 == 0 ? hi : hi - 1;
        ll dem = (cuoi - i) / 2 + 1;

        if (dem * d >= k) {
            ll so = i + (k - 1) / d * 2;
            cout << to_string(so)[(k - 1) % d] << '\n';
            break;
        }

        k -= dem * d;
        i = cuoi + 2;
        d++;
    }

    return 0;
}
