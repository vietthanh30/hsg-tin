// CANBANG - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 55: Code c++
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define maxn 100005

int n;
ll k;
ll a[maxn];
unordered_set<ll> s;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k;

    s.reserve(n * 2);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        s.insert(a[i]);
    }

    int ans = 0;
    for (int i = 0; i < n; i++) {
        if (s.count(a[i] - k) && s.count(a[i] + k)) {
            ans++;
        }
    }

    cout << ans;
    return 0;
}
