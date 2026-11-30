// TROCHOI3 - Trò chơi 3 (HSG9 Hà Nội 2024-2025, bài 4)
// Dạng 9: Mô phỏng thông minh. N tới 30000 -> bảng N*N = 9e8 ô, KHÔNG lưu được bảng.
// Ý tưởng: chỉ lưu danh sách các thao tác đã làm (mỗi lượt <= 2 thao tác).
//   Vị trí hiện tại của P = vị trí ban đầu của P, lần lượt áp dụng mọi thao tác cũ:
//     - dịch hàng r sang phải d ô: nếu P ở hàng r thì cột c -> (c-1+d) mod N + 1
//     - dịch cột c xuống d ô:      nếu P ở cột c thì hàng r -> (r-1+d) mod N + 1
//   Số lần dịch vòng tròn từ a đến b = min(d, N-d) với d = (b-a+N) mod N.
//   (Dịch trái t lần = dịch phải N-t lần nên chỉ cần lưu độ dịch phải/xuống.)
// Độ phức tạp: O(Q^2) = 4e6.
#include <bits/stdc++.h>
using namespace std;
struct Op { bool row; long long idx, d; };
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("TROCHOI3.INP", "r")) { freopen("TROCHOI3.INP", "r", stdin); freopen("TROCHOI3.OUT", "w", stdout); }
    long long n; int q;
    cin >> n >> q;
    vector<Op> ops;
    while (q--) {
        long long p, X, Y; cin >> p >> X >> Y;
        long long r = (p - 1) / n + 1, c = (p - 1) % n + 1;
        for (auto &o : ops) {
            if (o.row && r == o.idx) c = (c - 1 + o.d) % n + 1;
            if (!o.row && c == o.idx) r = (r - 1 + o.d) % n + 1;
        }
        long long dc = ((Y - c) % n + n) % n;   // dịch hàng r sang phải dc ô
        long long dr = ((X - r) % n + n) % n;   // dịch cột Y xuống dr ô
        cout << min(dc, n - dc) + min(dr, n - dr) << "\n";
        ops.push_back({true, r, dc});
        ops.push_back({false, Y, dr});
    }
}
