// GAME - Trò chơi (HSG9 - Đề kiểm tra số 2, bài 3) - bài "Frog" quen thuộc.
// f[i] = chi phí nhỏ nhất để tới ô i; f[1] = 0;
// f[i] = min{ f[j] + |h[i] - h[j]| : i-K <= j < i }.  O(N*K) = 10^7.
// Kết quả tối đa (N-1) * 10^4 ~ 10^9 vừa int, dùng long long cho chắc.
#include <bits/stdc++.h>
using namespace std;
int main() {
    if (fopen("GAME.INP", "r")) { freopen("GAME.INP", "r", stdin); freopen("GAME.OUT", "w", stdout); }
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n, k; cin >> n >> k;
    vector<long long> h(n), f(n, LLONG_MAX);
    for (auto &x : h) cin >> x;
    f[0] = 0;
    for (int i = 1; i < n; i++)
        for (int j = max(0, i - k); j < i; j++)
            f[i] = min(f[i], f[j] + llabs(h[i] - h[j]));
    cout << f[n - 1] << "\n";
}
