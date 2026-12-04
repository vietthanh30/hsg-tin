#include <bits/stdc++.h>
using namespace std;

// Nhân số lớn s (dạng xâu) với số nhỏ b
string nhan(string s, int b) {
    string kq = "";
    int nho = 0;

    for (int i = s.size() - 1; i >= 0; i--) {
        int x = (s[i] - '0') * b + nho;
        nho = x / 10;
        kq = char(x % 10 + '0') + kq;
    }

    while (nho > 0) {
        kq = char(nho % 10 + '0') + kq;
        nho /= 10;
    }

    return kq;
}

int main() {
    int n, k;
    cin >> n >> k;

    string s = "1";

    for (int i = 2; i <= n; i++)
        s = nhan(s, i);

    cout << s.substr(0, k) << '\n';
    return 0;
}
