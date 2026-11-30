// ROBOT4 - Thử thách robot (HSG9 Hà Nội 2023-2024, bài 4)
// Dạng 8: Quy hoạch động - quy về dãy con không giảm dài nhất (LIS).
// Robot chỉ đi phải / xuống / chéo xuống-phải => tập ô robot đi qua là một "chuỗi" ô
//   có hàng không giảm và cột không giảm. Ngược lại mọi chuỗi như vậy đều đi được.
// => Với mỗi số dư X: lấy các ô có A mod K = X theo thứ tự hàng rồi cột,
//    đáp án = độ dài dãy con KHÔNG GIẢM dài nhất của chỉ số cột.
// Tính trước cho mọi số dư xuất hiện (tổng N*M ô), truy vấn tra map, không có -> 0.
// Subtask M = 1: đếm số ô có A mod K = X.  M,N,K <= 300: QHĐ bảng cho mỗi X.
// Độ phức tạp: O(NM log(NM) + Q log).
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("ROBOT4.INP", "r")) { freopen("ROBOT4.INP", "r", stdin); freopen("ROBOT4.OUT", "w", stdout); }
    int n, m, q; long long k;
    cin >> n >> m >> q >> k;
    unordered_map<long long, vector<int>> cols;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) { long long a; cin >> a; cols[a % k].push_back(j); }
    unordered_map<long long, int> ans;
    for (auto &[r, c] : cols) {
        vector<int> tail;                       // LIS không giảm: dùng upper_bound
        for (int x : c) {
            auto it = upper_bound(tail.begin(), tail.end(), x);
            if (it == tail.end()) tail.push_back(x); else *it = x;
        }
        ans[r] = tail.size();
    }
    while (q--) {
        long long x; cin >> x;
        auto it = ans.find(x);
        cout << (it == ans.end() ? 0 : it->second) << "\n";
    }
}
