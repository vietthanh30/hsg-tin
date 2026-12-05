// TIEPSUC - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 69: Code c++
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000005;
long long a[MAXN], pref[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    for (int i = 1; i <= n; ++i) cin >> a[i];

    pref[0] = 0;
    for (int i = 1; i <= n; ++i) pref[i] = pref[i-1] + a[i];
    long long S = pref[n];

    long long ans = 0;
    int jL = 0;  // trái của khoảng j (đầu tiên thỏa pref[j] >= 2*pref[i])
    int jR = -1; // phải của khoảng j (lớn nhất thỏa pref[j] <= (S+pref[i])/2)

    for (int i = 0; i <= n; ++i) {
        if (jL < i) jL = i;
        if (jR < i-1) jR = i-1;
        // nâng jL lên để thỏa pref[jL] >= 2*pref[i]
        while (jL <= n && pref[jL] < 2LL * pref[i]) ++jL;

        // nâng jR lên để là chỉ số lớn nhất thỏa pref[jR] <= (S + pref[i]) / 2
        long long cap = (S + pref[i]) / 2LL;
        while (jR + 1 <= n && pref[jR + 1] <= cap) ++jR;

        // nếu tồn tại j trong [jL..jR], thì pref[i] hợp lệ
        if (jL <= jR && jL <= n) {
            if (pref[i] > ans) ans = pref[i];
        }
    }

    cout << ans << '\n';
    return 0;
}
