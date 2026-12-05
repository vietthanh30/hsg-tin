// KHOANGCACH - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 58: Code ct+
#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define maxn 100005

string s;
int n, q;
int cnt[maxn][26];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> s;
    n = s.size();
    s = " " + s; // đánh chỉ số từ 1

    // prefix count
    for (int i = 1; i <= n; i++) {
        for (int c = 0; c < 26; c++)
            cnt[i][c] = cnt[i - 1][c];
        cnt[i][s[i] - 'a']++;
    }

    cin >> q;
    while (q--) {
        int l, r;
        cin >> l >> r;

        vector<int> letters;
        for (int c = 0; c < 26; c++) {
            if (cnt[r][c] - cnt[l - 1][c] > 0)
                letters.push_back(c);
        }

        int ans = 0;
        int m = letters.size();
        for (int i = 0; i < m; i++) {
            for (int j = i + 1; j < m; j++) {
                int d = abs(letters[i] - letters[j]);
                int dist = min(d, 26 - d);
                ans = max(ans, dist);
            }
        }

        cout << ans << '\n';
    }

    return 0;
}
