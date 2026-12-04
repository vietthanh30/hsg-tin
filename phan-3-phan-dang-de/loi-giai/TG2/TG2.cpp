#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    while (n--) {
        int t;
        cin >> t;

        int tong = 8 * 60 + t;
        int gio = tong / 60;
        int phut = tong % 60;

        if (gio < 10)
            cout << 0;
        cout << gio << ':';

        if (phut < 10)
            cout << 0;
        cout << phut << '\n';
    }

    return 0;
}
