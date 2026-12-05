// KCNN1 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 82: Code
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<long long> a(N);
    for (int i = 0; i < N; i++) cin >> a[i];

    unordered_map<long long, int> last;
    int ans = INT_MAX;

    for (int i = 0; i < N; i++) {
        if (last.count(a[i])) {
            ans = min(ans, i - last[a[i]]);
        }

        last[a[i]] = i;
    }

    if (ans == INT_MAX) cout << -1;
    else cout << ans;

    return 0;
}
