// CARD - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 11: code c++
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    ll cur = 0;

    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;

        if (cur == 0)
            cur = x;
        else if (cur == x)
            cur = 0;
        else
            cur = max(cur, x);
    }

    cout << cur << '\n';
    return 0;
}
