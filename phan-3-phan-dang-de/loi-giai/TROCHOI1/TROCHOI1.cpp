// TROCHOI1 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 124: Code mẫu c++
#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(0);
  long long n, m;
  cin >> n >> m;
  vector<pair<long long, int>> v;
  for (int i = 0; i < n; i++) {
    long long x, y;
    cin >> x >> y;
    v.push_back({x + y, 1});
    v.push_back({y, 0});
  }
  sort(v.begin(), v.end(), greater<pair<long long, int>> ());
  long long ans = 0;
  for (auto [s, t] : v) {
    if (m <= 0) break;
    if (t == 0) {
      ans += m * s;
      break;
    } else {
      ans += s;
      m--;
    }
  }
  cout << ans << '\n';
  return 0;
}
