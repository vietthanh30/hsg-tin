#include <bits/stdc++.h>
using namespace std;

// Thay mọi chữ số x trong s bằng chữ số y rồi đổi ra số
int thay(string s, char x, char y) {
    for (char &c : s)
        if (c == x)
            c = y;
    return stoi(s);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string a, b;
    cin >> a >> b;

    // Nhỏ nhất: mọi chữ số 6 thành 5; lớn nhất: mọi chữ số 5 thành 6
    int nho = thay(a, '6', '5') + thay(b, '6', '5');
    int lon = thay(a, '5', '6') + thay(b, '5', '6');

    cout << nho << ' ' << lon << '\n';
    return 0;
}
