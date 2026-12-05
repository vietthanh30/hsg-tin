// PSTG - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 33: code c++
#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    int T;
    cin >> T;

    while (T--) {
        ll n;
        cin >> n;

        ll a = n / 2;
        ll b = n - a;

        cout << a << " " << b << '\n';
    }

    return 0;
}
