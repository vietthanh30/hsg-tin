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

// UCLN của ba số = UCLN(UCLN(a, b), c)
int ucln3(int a, int b, int c) {
    return ucln(ucln(a, b), c);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int a, b, c;
    cin >> a >> b >> c;

    cout << ucln3(a, b, c) << '\n';
    return 0;
}
