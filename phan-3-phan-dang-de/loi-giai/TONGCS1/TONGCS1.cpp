#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ll n;
    cin >> n;

    int s = 0;

    while (n > 0) {
        s += n % 10;
        n /= 10;
    }

    // Số nhỏ nhất có tổng chữ số s: chữ số đầu là s % 9, sau đó toàn chữ số 9
    string ans = "";

    if (s % 9 != 0)
        ans += char('0' + s % 9);

    ans += string(s / 9, '9');

    cout << ans << '\n';
    return 0;
}
