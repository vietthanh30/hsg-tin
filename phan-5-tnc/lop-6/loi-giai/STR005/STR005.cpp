#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    getline(cin, s);

    // Duyệt từ kí tự cuối về kí tự đầu
    string t = "";
    for (int i = s.size() - 1; i >= 0; i--)
        t += s[i];

    cout << t << '\n';
    return 0;
}
