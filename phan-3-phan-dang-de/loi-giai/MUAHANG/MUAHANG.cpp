// MUAHANG - Mua hàng (HSG9 Hà Nội 2024-2025, bài 5)
// Dạng 8: Quy hoạch động theo "tầng" (sản phẩm 1, 2, ..., M).
// dp[i] = thời gian nhỏ nhất để mua xong sản phẩm A[i] tại quầy i.
//   A[i] = 1      : dp[i] = T[i]
//   A[i] = v > 1  : dp[i] = T[i] + min_{A[j] = v-1} (dp[j] + |i - j|)
// Bỏ dấu giá trị tuyệt đối bằng 2 lượt quét:
//   j < i : dp[j] + i - j = i + (dp[j] - j)   -> quét trái sang phải, giữ min(dp[j]-j)
//   j > i : dp[j] + j - i = (dp[j] + j) - i   -> quét phải sang trái, giữ min(dp[j]+j)
// Subtask N<=2000: duyệt mọi j, O(N^2). Full: O(N).
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("MUAHANG.INP", "r")) { freopen("MUAHANG.INP", "r", stdin); freopen("MUAHANG.OUT", "w", stdout); }
    int n, m; cin >> n >> m;
    vector<int> a(n + 1);
    vector<long long> t(n + 1), dp(n + 1, LLONG_MAX);
    vector<vector<int>> pos(m + 1);
    for (int i = 1; i <= n; i++) { cin >> a[i]; pos[a[i]].push_back(i); }
    for (int i = 1; i <= n; i++) cin >> t[i];
    for (int i : pos[1]) dp[i] = t[i];
    const long long INF = LLONG_MAX / 4;
    for (int v = 2; v <= m; v++) {
        const vector<int> &P = pos[v - 1], &C = pos[v];
        vector<long long> best(C.size(), INF);
        // trái -> phải
        long long mn = INF; size_t p = 0;
        for (size_t k = 0; k < C.size(); k++) {
            while (p < P.size() && P[p] < C[k]) { mn = min(mn, dp[P[p]] - P[p]); p++; }
            if (mn < INF) best[k] = min(best[k], C[k] + mn);
        }
        // phải -> trái
        mn = INF; long long pp = (long long)P.size() - 1;
        for (long long k = (long long)C.size() - 1; k >= 0; k--) {
            while (pp >= 0 && P[pp] > C[k]) { mn = min(mn, dp[P[pp]] + P[pp]); pp--; }
            if (mn < INF) best[k] = min(best[k], mn - C[k]);
        }
        for (size_t k = 0; k < C.size(); k++) dp[C[k]] = t[C[k]] + best[k];
    }
    long long ans = LLONG_MAX;
    for (int i : pos[m]) ans = min(ans, dp[i]);
    cout << ans << "\n";
}
