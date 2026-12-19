#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // N có thể rất lớn nên đọc dạng xâu
    string s;
    cin >> s;

    sort(s.begin(), s.end(), greater<char>());

    cout << s << '\n';
    return 0;
}
