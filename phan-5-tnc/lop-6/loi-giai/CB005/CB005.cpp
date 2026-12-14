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

// Chia cả tử và mẫu cho UCLN của chúng
void rut_gon(int tu, int mau) {
    int g = ucln(tu, mau);
    cout << tu / g << ' ' << mau / g << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int tu, mau;
        cin >> tu >> mau;
        rut_gon(tu, mau);
    }
    return 0;
}
