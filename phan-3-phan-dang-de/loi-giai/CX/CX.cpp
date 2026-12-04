#include <bits/stdc++.h>
using namespace std;

int main() {
    string s1, s2;
    cin >> s1 >> s2;

    string ans = "";
    int u = 0, v = 0;

    // Mỗi bước chọn ký tự lớn nhất còn xuất hiện ở phần còn lại của cả hai xâu,
    // lấy lần xuất hiện sớm nhất để phần còn lại dài nhất
    while (true) {
        bool tim_thay = false;

        for (char c = 'z'; c >= 'a'; c--) {
            int p = s1.find(c, u);
            int q = s2.find(c, v);

            if (p != -1 && q != -1) {
                ans += c;
                u = p + 1;
                v = q + 1;
                tim_thay = true;
                break;
            }
        }

        if (!tim_thay)
            break;
    }

    if (ans == "")
        cout << -1 << '\n';
    else
        cout << ans << '\n';

    return 0;
}
