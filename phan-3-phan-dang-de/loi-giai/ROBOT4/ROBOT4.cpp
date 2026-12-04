#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    ll k;
    cin >> n >> m >> q >> k;

    // cot[x] = chỉ số cột của các ô có A mod k = x, theo thứ tự hàng rồi cột
    unordered_map<ll, vector<int>> cot;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            ll a;
            cin >> a;
            cot[a % k].push_back(j);
        }
    }

    // Robot đi qua các ô có hàng và cột không giảm
    // => đáp án = dãy con không giảm dài nhất của chỉ số cột
    unordered_map<ll, int> kq;

    for (auto &it : cot) {
        vector<int> lis;

        for (int x : it.second) {
            int p = upper_bound(lis.begin(), lis.end(), x) - lis.begin();

            if (p == (int)lis.size())
                lis.push_back(x);
            else
                lis[p] = x;
        }

        kq[it.first] = lis.size();
    }

    // Trả lời truy vấn
    while (q--) {
        ll x;
        cin >> x;

        if (kq.count(x))
            cout << kq[x] << '\n';
        else
            cout << 0 << '\n';
    }

    return 0;
}
