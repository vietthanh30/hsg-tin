#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int N = 5005;
const int Q = 100005;

int n, t, q;
vector<pair<int, int>> thao_tac[3][N];    // thao_tac[k][rc] = các đoạn (x, y)
vector<int> hoi_hang[N], hoi_cot[N];      // các câu hỏi theo hàng / theo cột
int u[Q], v[Q];
ll ans[Q];
ll dp[N], dq[N], val[N];

// Cộng p * i + q cho mọi i trong [l, r] bằng hai mảng hiệu
void cong(int l, int r, ll p, ll q) {
    if (l > r)
        return;

    dp[l] += p;
    dp[r + 1] -= p;
    dq[l] += q;
    dq[r + 1] -= q;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> t;

    for (int i = 1; i <= t; i++) {
        int k, rc, x, y;
        cin >> k >> rc >> x >> y;

        if (x > y)
            swap(x, y);

        thao_tac[k][rc].push_back({x, y});
    }

    cin >> q;

    for (int i = 1; i <= q; i++) {
        cin >> u[i] >> v[i];
        hoi_hang[u[i]].push_back(i);
        hoi_cot[v[i]].push_back(i);
    }

    // Ô (u, v) = đóng góp các thao tác trên hàng u + các thao tác trên cột v
    for (int k = 1; k <= 2; k++) {
        for (int rc = 1; rc <= n; rc++) {
            vector<int> &hoi = (k == 1 ? hoi_hang[rc] : hoi_cot[rc]);

            if (hoi.empty() || thao_tac[k][rc].empty())
                continue;

            fill(dp, dp + n + 2, 0);
            fill(dq, dq + n + 2, 0);

            // Hình nón trên [x, y]: tăng 1, 2, 3, ... rồi giảm ..., 2, 1
            for (auto it : thao_tac[k][rc]) {
                int x = it.first, y = it.second;
                int h = (y - x + 2) / 2;

                cong(x, x + h - 1, 1, 1 - x);
                cong(x + h, y, -1, y + 1);
            }

            ll p = 0, s = 0;

            for (int i = 1; i <= n; i++) {
                p += dp[i];
                s += dq[i];
                val[i] = p * i + s;
            }

            for (int id : hoi) {
                if (k == 1)
                    ans[id] += val[v[id]];
                else
                    ans[id] += val[u[id]];
            }
        }
    }

    for (int i = 1; i <= q; i++)
        cout << ans[i] << '\n';

    return 0;
}
