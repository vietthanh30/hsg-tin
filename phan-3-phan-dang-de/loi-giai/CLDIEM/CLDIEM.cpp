// CLDIEM - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 80: Code
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    long long mx = LLONG_MIN, mn = LLONG_MAX;
    for (int i = 0; i < n; i++) {
        long long m, v;
        cin >> m >> v;
        long long t = m + v;
        mx = max(mx, t);
        mn = min(mn, t);
    }

    cout << mx - mn << "\n";
    return 0;
}
