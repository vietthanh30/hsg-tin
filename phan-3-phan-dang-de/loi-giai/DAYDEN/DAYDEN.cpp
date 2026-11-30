// DAYDEN - Dây đèn (HSG9 Hà Nội 2024-2025, bài 3)
// Dạng 6: Sắp xếp + tìm kiếm nhị phân (N tới 1e9 nên không dùng mảng hiệu được).
// Ý tưởng: bóng P bị đổi màu bởi lệnh X khi |X - P| <= K, tức X thuộc [P-K, P+K].
//   Đếm số X trong đoạn đó bằng upper_bound - lower_bound trên mảng X đã sắp xếp.
//   Số lần đổi lẻ -> đỏ (D), chẵn -> vàng (V).
// Subtask N<=1e5: có thể dùng mảng hiệu (tăng đoạn [X-K, X+K]) rồi cộng dồn.
// Độ phức tạp: O((M + Q) log M).
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("DAYDEN.INP", "r")) { freopen("DAYDEN.INP", "r", stdin); freopen("DAYDEN.OUT", "w", stdout); }
    long long n, m, q, k;
    cin >> n >> m >> q >> k;
    vector<long long> x(m);
    for (auto &v : x) cin >> v;
    sort(x.begin(), x.end());
    string out;
    while (q--) {
        long long p; cin >> p;
        long long c = upper_bound(x.begin(), x.end(), p + k) - lower_bound(x.begin(), x.end(), p - k);
        out += (c % 2 ? "D\n" : "V\n");
    }
    cout << out;
}
