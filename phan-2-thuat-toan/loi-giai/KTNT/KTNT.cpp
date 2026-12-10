// KTNT - tự viết (sách chỉ có đoạn hàm)
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n;
    cin >> n;

    // Thử chia đến căn n
    bool nt = n >= 2;
    for (ll i = 2; i * i <= n; i++)
        if (n % i == 0) {
            nt = false;
            break;
        }

    cout << (nt ? "co" : "khong") << '\n';
    return 0;
}
