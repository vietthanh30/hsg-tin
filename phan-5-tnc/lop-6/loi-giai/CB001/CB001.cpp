#include <bits/stdc++.h>
using namespace std;

// Thuật toán Euclid: ucln(a, b) = ucln(b, a % b)
int ucln(int a, int b) {
    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int a, b;
        cin >> a >> b;
        cout << ucln(a, b) << '\n';
    }
    return 0;
}
