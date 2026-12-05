// PTBT - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 48: code c++
#include <bits/stdc++.h>
using namespace std;

struct Q {
    int b, id;

    bool operator < (const Q &o) const {
        return b > o.b;
    }
};

int main() {
    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        pair<int, int> a[100005];

        for (int i = 1; i <= n; i++)
            cin >> a[i].first >> a[i].second;

        sort(a + 1, a + n + 1);

        auto ok = [&](int m) {
            priority_queue<Q> pq;
            int p = 1;

            for (int t = 1; t <= 1000; t++) {
                while (p <= n && a[p].first <= t) {
                    pq.push({a[p].second, p});
                    p++;
                }

                if (!pq.empty() && pq.top().b < t)
                    return false;

                for (int j = 1; j <= m && !pq.empty(); j++)
                    pq.pop();
            }

            return p > n && pq.empty();
        };

        int l = 1, r = n;

        while (l < r) {
            int m = (l + r) / 2;

            if (ok(m))
                r = m;
            else
                l = m + 1;
        }

        cout << l << '\n';
    }

    return 0;
}
