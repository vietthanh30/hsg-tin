// TL - Triển lãm (HSG9 Hà Nội 2022-2023, bài 4)
// Dạng 7: Sắp xếp + tổng tiền tố + max tiền tố.
// Sắp xếp theo kích thước A. Nếu chọn tranh nhỏ nhất i và lớn nhất j thì nên chọn
//   TẤT CẢ tranh ở giữa (B > 0 làm S tăng, không làm đổi Amax - Amin).
// H(i, j) = (P[j] - P[i-1]) - (A[j] - A[i]) = (P[j] - A[j]) + (A[i] - P[i-1]).
// Duyệt j, giữ max_{i<=j}(A[i] - P[i-1]).  Subtask n<=5000: duyệt cặp (i, j), O(n^2).
// Độ phức tạp: O(n log n). A tới 1e15 -> long long.
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("TL.INP", "r")) { freopen("TL.INP", "r", stdin); freopen("TL.OUT", "w", stdout); }
    int n; cin >> n;
    vector<pair<long long, long long>> p(n);
    for (auto &[a, b] : p) cin >> a >> b;
    sort(p.begin(), p.end());
    long long pre = 0, bestI = LLONG_MIN, ans = LLONG_MIN;
    for (int j = 0; j < n; j++) {
        bestI = max(bestI, p[j].first - pre);   // i = j: A[j] - P[j-1]
        pre += p[j].second;                     // P[j]
        ans = max(ans, pre - p[j].first + bestI);
    }
    cout << ans << "\n";
}
