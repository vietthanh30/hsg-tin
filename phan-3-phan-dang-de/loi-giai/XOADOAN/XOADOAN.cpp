// XOADOAN - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 61: Code c++
#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define maxn 100005

int n;
ll a[maxn];
ll s;
ll p[maxn];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    cin >> s;

    ll total = 0;
    for (int i = 1; i <= n; i++) total += a[i];

    // Không cần xóa
    if (total <= s) {
        cout << 0;
        return 0;
    }

    ll x = total - s;

    // prefix sum
    p[0] = 0;
    for (int i = 1; i <= n; i++) {
        p[i] = p[i - 1] + a[i];
    }

    deque<int> dq;
    int ans = n + 1;
    for (int i = 0; i <= n; i++) {
        while (!dq.empty() && p[i] - p[dq.front()] >= x) {
            ans = min(ans, i - dq.front());
            dq.pop_front();
        }

        while (!dq.empty() && p[i] <= p[dq.back()]) {
            dq.pop_back();
        }

        dq.push_back(i);
    }

    if (ans == n + 1)
        cout << -1;
    else
        cout << ans;

    return 0;
}
