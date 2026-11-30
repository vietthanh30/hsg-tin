// TROCHOI1 - Trò chơi 1 (HSG9 Hà Nội 2023-2024, bài 3)
// Dạng 5: Tham lam + sắp xếp + tổng tiền tố + tìm kiếm nhị phân.
// Gọi v[i] = s[i] + e[i] (lần nâng cấp đầu tiên của kỹ năng i).
// Một cách chơi = chọn tập S các kỹ năng được nâng cấp (mỗi cái lần đầu được v[i]),
//   các lượt còn lại dồn hết vào kỹ năng j có e lớn nhất trong S.
// Cố định j (kỹ năng "cày"): tổng = v[j] + (M-1-k)*e[j] + (tổng k giá trị v lớn nhất
//   của các kỹ năng khác), chỉ lấy kỹ năng i có v[i] > e[j] (lấy thì lợi hơn cày thêm 1 lượt),
//   và k <= M-1. Thử mọi j, lấy max.
// Subtask M = 2: thử mọi cặp/ chọn 1 kỹ năng 2 lần. Full: O(N log N).
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("TROCHOI1.INP", "r")) { freopen("TROCHOI1.INP", "r", stdin); freopen("TROCHOI1.OUT", "w", stdout); }
    int n; long long m; cin >> n >> m;
    vector<long long> s(n), e(n), v(n);
    for (int i = 0; i < n; i++) { cin >> s[i] >> e[i]; v[i] = s[i] + e[i]; }
    vector<long long> sv = v;
    sort(sv.begin(), sv.end(), greater<long long>());
    vector<long long> pre(n + 1, 0);
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + sv[i];
    long long best = 0;
    for (int j = 0; j < n; j++) {
        // số phần tử có v > e[j] (mảng giảm dần)
        long long c = lower_bound(sv.begin(), sv.end(), e[j], greater<long long>()) - sv.begin();
        long long k = min(c - 1, m - 1);                   // trừ chính j (v[j] > e[j] luôn đúng)
        long long idx = lower_bound(sv.begin(), sv.end(), v[j], greater<long long>()) - sv.begin();
        long long sumOthers = (idx < k + 1) ? pre[k + 1] - v[j] : pre[k];
        long long total = v[j] + (m - 1 - k) * e[j] + sumOthers;
        best = max(best, total);
    }
    cout << best << "\n";
}
