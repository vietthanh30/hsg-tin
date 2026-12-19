#include <bits/stdc++.h>
using namespace std;

int cnt[256];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    // Đếm số lần xuất hiện của từng kí tự
    for (char c : s)
        cnt[(int)c]++;

    for (char c = 'a'; c <= 'z'; c++)
        if (cnt[(int)c] > 0)
            cout << c << ' ' << cnt[(int)c] << '\n';
    return 0;
}
