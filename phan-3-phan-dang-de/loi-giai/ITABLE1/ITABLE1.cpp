// ITABLE1 - Tăng bảng (HSG9 Hà Nội 2020-2021, bài 4)
// Dạng 7: Mảng hiệu cho "tăng đoạn theo cấp số cộng" + xử lý offline theo hàng/cột.
// Thao tác trên một hàng chỉ ảnh hưởng hàng đó => A(u,v) = (đóng góp các thao tác hàng u tại cột v)
//   + (đóng góp các thao tác cột v tại hàng u). Xử lý riêng từng hàng/cột có câu hỏi.
// Hình nón trên đoạn [x, y], len = y-x+1, h = (len+1)/2:
//   i trong [x, x+h-1]: cộng i + (1 - x)      (1, 2, 3, ...)
//   i trong [x+h, y]  : cộng -i + (y + 1)     (..., 2, 1)
// Cộng "p*i + q" trên đoạn [l, r] bằng 2 mảng hiệu: hệ số P và hằng số Q.
// Độ phức tạp: O(N^2 + T + Q) bộ nhớ O(N).
#include <bits/stdc++.h>
using namespace std;
int N;
vector<long long> DP, DQ;
void addLinear(int l, int r, long long p, long long q) {
    if (l > r) return;
    DP[l] += p; DP[r + 1] -= p; DQ[l] += q; DQ[r + 1] -= q;
}
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("ITABLE.INP", "r")) { freopen("ITABLE.INP", "r", stdin); freopen("ITABLE.OUT", "w", stdout); }
    int T; cin >> N >> T;
    vector<vector<pair<int, int>>> ops[3];                 // ops[k][rc] = các đoạn (x, y)
    ops[1].resize(N + 1); ops[2].resize(N + 1);
    for (int i = 0; i < T; i++) {
        int k, rc, x, y; cin >> k >> rc >> x >> y;
        if (x > y) swap(x, y);
        ops[k][rc].push_back({x, y});
    }
    int Q; cin >> Q;
    vector<int> qu(Q), qv(Q);
    vector<long long> ans(Q, 0);
    vector<vector<int>> byRow(N + 1), byCol(N + 1);
    for (int i = 0; i < Q; i++) { cin >> qu[i] >> qv[i]; byRow[qu[i]].push_back(i); byCol[qv[i]].push_back(i); }
    DP.assign(N + 2, 0); DQ.assign(N + 2, 0);
    vector<long long> val(N + 1);
    for (int k = 1; k <= 2; k++)
        for (int line = 1; line <= N; line++) {
            auto &qs = (k == 1 ? byRow[line] : byCol[line]);
            if (qs.empty() || ops[k][line].empty()) continue;
            fill(DP.begin(), DP.end(), 0); fill(DQ.begin(), DQ.end(), 0);
            for (auto [x, y] : ops[k][line]) {
                int h = (y - x + 2) / 2;
                addLinear(x, x + h - 1, 1, 1 - x);
                addLinear(x + h, y, -1, y + 1);
            }
            long long p = 0, q = 0;
            for (int i = 1; i <= N; i++) { p += DP[i]; q += DQ[i]; val[i] = p * i + q; }
            for (int id : qs) ans[id] += val[k == 1 ? qv[id] : qu[id]];
        }
    for (int i = 0; i < Q; i++) cout << ans[i] << "\n";
}
