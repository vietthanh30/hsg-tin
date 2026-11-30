// IMPPOS - Vị trí quan trọng (Tin học trẻ bảng B, vòng chung khảo 2021-2022, bài 3)
// Dạng 8: QHĐ - dãy con không giảm dài nhất (LIS) O(k log k), m, n tới 1e9 nên làm trên các điểm quà.
// Đi phải/xuống => tập quà nhặt được là chuỗi điểm có x không giảm và y không giảm.
// Sắp xếp theo (x, y); f[i] = chuỗi dài nhất KẾT THÚC tại i, g[i] = dài nhất BẮT ĐẦU tại i.
// Điểm i nằm trên một chuỗi tối ưu <=> f[i] + g[i] - 1 = L.
// Điểm i quan trọng <=> nó nằm trên chuỗi tối ưu và là điểm DUY NHẤT có f = f[i] trong số đó
//   (mọi chuỗi tối ưu đều phải đi qua đúng một điểm có f = t, với mỗi t = 1..L).
#include <bits/stdc++.h>
using namespace std;
vector<int> lnds(const vector<long long> &y) {          // f[i] = độ dài LNDS kết thúc tại i
    vector<long long> tail; vector<int> f(y.size());
    for (size_t i = 0; i < y.size(); i++) {
        auto it = upper_bound(tail.begin(), tail.end(), y[i]);
        f[i] = it - tail.begin() + 1;
        if (it == tail.end()) tail.push_back(y[i]); else *it = y[i];
    }
    return f;
}
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("IMPPOS.INP", "r")) { freopen("IMPPOS.INP", "r", stdin); freopen("IMPPOS.OUT", "w", stdout); }
    long long m, n; int k; cin >> m >> n >> k;
    vector<pair<long long, long long>> p(k);
    for (auto &[x, y] : p) cin >> x >> y;
    sort(p.begin(), p.end());
    vector<long long> y(k), ry(k);
    for (int i = 0; i < k; i++) { y[i] = p[i].second; ry[i] = -p[k - 1 - i].second; }
    vector<int> f = lnds(y), gr = lnds(ry);
    int L = *max_element(f.begin(), f.end());
    vector<int> cnt(L + 2, 0);
    vector<bool> onOpt(k);
    for (int i = 0; i < k; i++) {
        int g = gr[k - 1 - i];
        onOpt[i] = (f[i] + g - 1 == L);
        if (onOpt[i]) cnt[f[i]]++;
    }
    int ans = 0;
    for (int i = 0; i < k; i++) if (onOpt[i] && cnt[f[i]] == 1) ans++;
    cout << ans << "\n";
}
