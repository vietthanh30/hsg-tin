// TIMSO2 - tự viết (sách chỉ có code Python)
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll k;
    cin >> k;

    // Mỗi 10 số liên tiếp có 4 số lẻ không chia hết cho 5: 1, 3, 7, 9
    int du[4] = {1, 3, 7, 9};
    ll nhom = (k - 1) / 4;

    cout << nhom * 10 + du[(k - 1) % 4] << '\n';
    return 0;
}
