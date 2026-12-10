#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    getline(cin, s);

    // Kí tự cuối có chỉ số n - 1
    cout << s[s.size() - 1] << '\n';
    return 0;
}
