#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = s.size();

    // Mở rộng sang hai bên từ mỗi tâm: tâm là một kí tự (j = i) hoặc giữa hai kí tự (j = i + 1)
    int ans = 1;
    for (int tam = 0; tam < n; tam++)
        for (int le = 0; le <= 1; le++) {
            int i = tam, j = tam + le;
            while (i >= 0 && j < n && s[i] == s[j]) {
                i--;
                j++;
            }
            ans = max(ans, j - i - 1);
        }

    cout << ans << '\n';
    return 0;
}
