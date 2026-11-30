// BONUS2 - Phần thưởng (Tin học trẻ bảng B, vòng chung khảo 2021-2022, bài 2)
// Dạng 4: Đếm theo khóa với tọa độ lớn (N tới 1e9 -> không có mảng N*N).
// Đảo chiều suy nghĩ: thay vì thử mọi ô đặt Mã, từ mỗi ô thưởng "phát" giá trị C
//   tới 8 ô mà Mã đứng ở đó khống chế được nó. Gom tổng theo ô (sort hoặc map),
//   bỏ những ô có thưởng, lấy max.  O(8K log(8K)).
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("BONUS2.INP", "r")) { freopen("BONUS2.INP", "r", stdin); freopen("BONUS2.OUT", "w", stdout); }
    long long n; int k; cin >> n >> k;
    const int dx[8] = {1, 1, -1, -1, 2, 2, -2, -2}, dy[8] = {2, -2, 2, -2, 1, -1, 1, -1};
    vector<long long> bonusCell;
    vector<pair<long long, long long>> hit;   // (mã ô, giá trị)
    auto key = [&](long long u, long long v) { return u * (n + 1) + v; };
    for (int i = 0; i < k; i++) {
        long long u, v, c; cin >> u >> v >> c;
        bonusCell.push_back(key(u, v));
        for (int d = 0; d < 8; d++) {
            long long x = u + dx[d], y = v + dy[d];
            if (x >= 1 && x <= n && y >= 1 && y <= n) hit.push_back({key(x, y), c});
        }
    }
    sort(bonusCell.begin(), bonusCell.end());
    sort(hit.begin(), hit.end());
    long long best = 0;
    for (size_t i = 0; i < hit.size();) {
        size_t j = i; long long sum = 0;
        while (j < hit.size() && hit[j].first == hit[i].first) sum += hit[j++].second;
        if (!binary_search(bonusCell.begin(), bonusCell.end(), hit[i].first)) best = max(best, sum);
        i = j;
    }
    cout << best << "\n";
}
