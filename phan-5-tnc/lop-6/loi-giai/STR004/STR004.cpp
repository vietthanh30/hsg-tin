#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    getline(cin, s);

    // Đếm kí tự nằm trong khoảng '0'..'9'
    int dem = 0;
    for (char c : s)
        if (c >= '0' && c <= '9')
            dem++;

    cout << dem << '\n';
    return 0;
}
