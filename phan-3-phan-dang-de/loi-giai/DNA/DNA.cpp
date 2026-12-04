#include <bits/stdc++.h>
using namespace std;

char bo_sung(char x) {
    if (x == 'A') return 'T';
    if (x == 'T') return 'A';
    if (x == 'G') return 'C';
    return 'G';
}

int main() {
    string s;
    cin >> s;

    string ans = "";
    long long so = 0;

    for (char x : s) {
        if (isdigit(x)) {
            so = so * 10 + (x - '0');
        }
        else {
            ans.append(so, bo_sung(x));
            so = 0;
        }
    }

    cout << ans << '\n';
    return 0;
}
