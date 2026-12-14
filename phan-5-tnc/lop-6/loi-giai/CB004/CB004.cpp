#include <bits/stdc++.h>
using namespace std;

int ucln(int a, int b) {
    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

bool nguyen_to_cung_nhau(int a, int b) {
    return ucln(a, b) == 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int a, b;
        cin >> a >> b;
        if (nguyen_to_cung_nhau(a, b))
            cout << "YES" << '\n';
        else
            cout << "NO" << '\n';
    }
    return 0;
}
