// DCB - Đoạn cân bằng (Tin học trẻ bảng B, vòng sơ khảo 2020-2021, bài 2)
// Dạng 7: Tổng tiền tố + đếm bằng map.
// P[0..n] là tổng tiền tố. Đoạn (l, r] cân bằng <=> P[l] = P[r]. Đoạn chứa i <=> l <= i-1 < i <= r.
// cnt(i) = sum_v Left[v] * Right[v] với Left[v] = #{l <= i-1 : P[l] = v}, Right[v] = #{r >= i : P[r] = v}.
// Khi i -> i+1, chỉ chỉ số i chuyển từ Right sang Left => cập nhật tổng S trong O(1) (+ map).
// Subtask n <= 300: duyệt mọi đoạn O(n^3); n <= 1000: O(n^2) với tổng tiền tố.
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("DCB.INP", "r")) { freopen("DCB.INP", "r", stdin); freopen("DCB.OUT", "w", stdout); }
    int n; cin >> n;
    vector<long long> P(n + 1, 0);
    for (int i = 1; i <= n; i++) { long long a; cin >> a; P[i] = P[i - 1] + a; }
    // nén giá trị để dùng mảng thay vì map
    vector<long long> vals(P.begin(), P.end());
    sort(vals.begin(), vals.end()); vals.erase(unique(vals.begin(), vals.end()), vals.end());
    vector<int> id(n + 1);
    for (int i = 0; i <= n; i++) id[i] = lower_bound(vals.begin(), vals.end(), P[i]) - vals.begin();
    vector<long long> Lc(vals.size(), 0), Rc(vals.size(), 0);
    Lc[id[0]] = 1;
    for (int i = 1; i <= n; i++) Rc[id[i]]++;
    long long S = Lc[id[0]] * Rc[id[0]];
    string out;
    for (int i = 1; i <= n; i++) {
        out += to_string(S) + (i == n ? "\n" : " ");
        int v = id[i];                      // chuyển chỉ số i từ Right sang Left
        S -= Lc[v] * Rc[v];
        Rc[v]--; Lc[v]++;
        S += Lc[v] * Rc[v];
    }
    cout << out;
}
