// DOANTOT - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 135: code c++ 1
#include "bits/stdc++.h"
using namespace std;

#define int long long

const int maxn = 2e5 + 5;
const int inf = 2e9;
const int mod = 1e9 + 7;
int n;
pair<int, int> a[maxn];

struct interval{
  int l, r, w;
  bool operator <(const interval &o) const{
      return r < o.r;
  }
};

multiset<interval> s;

int power(int a, int b){
    if(b == 0) return 1;
    int ans = power(a, b / 2);
    ans = (ans * ans) % mod;
    if(b & 1) return (ans * a) % mod;
    else return ans;
}
int inv(int x){
    return power(x, mod - 2);
}

void solve(){
    cin >> n;
    for(int i = 1; i <= n; ++i){
        cin >> a[i].first >> a[i].second;
    }
    int weight = 1;
    for(int i = 1; i <= n; ++i){
        int l = a[i].first, r = a[i].second, cur_weight = 1;
        while(true) {
            auto it = s.lower_bound({-inf, l, 0});
            if(it == s.end() || it->l > r) break;

            l = min(l, it->l);
            r = max(r, it->r);
            cur_weight += it->w;
            weight = weight * inv(it->w) % mod;
            s.erase(it);
        }
        s.insert({l, r, cur_weight});
        weight = weight * cur_weight % mod;
        cout << weight << "\n";
    }

}
signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    // freopen("doantot.inp", "r", stdin);
    // freopen("doantot.out", "w", stdout);

    solve();
    return 0;
}
