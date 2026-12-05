// PTBT - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 50: code c++
#include <bits/stdc++.h>
using namespace std;

struct Q {
    long long b;
    int id;

    bool operator < (const Q &o) const {
        return b > o.b;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<pair<long long, long long>> a(n);

        for (int i = 0; i < n; i++)
            cin >> a[i].first >> a[i].second;

        sort(a.begin(), a.end());

        auto ok = [&](int m) {
            priority_queue<Q> pq;
            int p = 0;
            long long t = 0;

            while (p < n || !pq.empty()) {
                if (pq.empty())
                    t = max(t, a[p].first);

                while (p < n && a[p].first <= t) {
                    pq.push({a[p].second, p});
                    p++;
                }

                if (!pq.empty() && pq.top().b < t)
                    return false;

                int z = m;

                while (z-- && !pq.empty())
                    pq.pop();

                if (!pq.empty())
                    t++;
            }

            return true;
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
