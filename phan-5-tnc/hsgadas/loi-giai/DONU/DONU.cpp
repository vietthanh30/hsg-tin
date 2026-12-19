#include <bits/stdc++.h>
using namespace std;

const int N = 1e6 + 5;
int trai[N], phai[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    string s;
    cin >> n >> k >> s;
    s = ' ' + s;

    // trai[i]: số kí tự 1 liên tiếp kết thúc tại i, phai[i]: số kí tự 1 liên tiếp bắt đầu từ i
    for (int i = 1; i <= n; i++)
        if (s[i] == '1')
            trai[i] = trai[i - 1] + 1;
    for (int i = n; i >= 1; i--)
        if (s[i] == '1')
            phai[i] = phai[i + 1] + 1;

    // Đổi đoạn [i, i + k - 1] thành toàn 1 rồi nối với hai bên
    int ans = 0;
    for (int i = 1; i + k - 1 <= n; i++)
        ans = max(ans, trai[i - 1] + k + phai[i + k]);

    cout << ans << '\n';
    return 0;
}
