#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    getline(cin, s);

    // So sánh từng cặp kí tự đối xứng s[i] và s[n - 1 - i]
    int n = s.size();
    int ok = 1;
    for (int i = 0; i < n / 2; i++)
        if (s[i] != s[n - 1 - i])
            ok = 0;

    cout << ok << '\n';
    return 0;
}
