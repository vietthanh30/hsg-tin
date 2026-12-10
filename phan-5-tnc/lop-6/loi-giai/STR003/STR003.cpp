#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    // Chữ cái thứ 5 và thứ 9 có chỉ số 4 và 8
    char a = toupper(s[4]);
    char b = toupper(s[8]);

    cout << a << ' ' << b << '\n';
    return 0;
}
