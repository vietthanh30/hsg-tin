// MUASACH1 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 42: code c++
#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int N = 100005;

ll a[N];
int dq[N];

int main() {
    int n, k;
    cin >> n >> k;

    for (int i = 1; i <= n; i++)
        cin >> a[i];

    while (k--) {
        ll S;
        cin >> S;

        int l = 1, hd = 1, tl = 0;
        ll sum = 0;

        int ans = 0;

        for (int r = 1; r <= n; r++) {
            sum += a[r];

            while (hd <= tl && a[dq[tl]] <= a[r])
                tl--;

            dq[++tl] = r;

            while (l <= r) {
                ll mx = a[dq[hd]];

                if (sum - (mx + 1) / 2 <= S)
                    break;

                if (dq[hd] == l)
                    hd++;

                sum -= a[l++];
            }

            ans = max(ans, r - l + 1);
        }

        cout << ans << '\n';
    }

    return 0;
}
