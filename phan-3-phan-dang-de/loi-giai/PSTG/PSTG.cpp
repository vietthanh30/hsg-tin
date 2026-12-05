// PSTG - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 34: code ct+
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    int T;
    cin >> T;

    while (T--) {
        ll n, a, b;
        cin >> n;

        if (n & 1) {
            a = n / 2;
        }

        else if (n == 2) {
            a = 1;
        }

        else if (n % 4 == 0) {
            a = n / 2 - 1;
        }

        else {
            a = n / 2 - 2;
        }

        b = n - a;

        cout << a << " " << b << '\n';
    }

    return 0;
}
