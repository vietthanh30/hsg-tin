// UOCCP - tự viết (sách chỉ có code Python)
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n;
    cin >> n;

    // Thử i từ căn n trở xuống, i*i đầu tiên chia hết n là ước chính phương lớn nhất
    ll i = sqrtl(n);
    while (i * i > n)
        i--;
    while (n % (i * i) != 0)
        i--;

    cout << i * i << '\n';
    return 0;
}
