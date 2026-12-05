// CHIAMANG - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 154: Code:
#include<bits/stdc++.h>
using namespace std;

void fre() {
    if(fopen("CHIAMANG.inp", "r")) {
        freopen("CHIAMANG.inp", "r", stdin);
        freopen("CHIAMANG.out", "w", stdout);
    }
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
}

int n, a[100005], R[100005], L[100005];
long long pre[100005], suf[100005];
map<long long, int> mp;
map<pair<long long, long long>, int> pos;

void read() {
    cin >> n;
    for(int i = 1; i <= n; ++i)
        cin >> a[i];
}

void solve() {
    mp[0] = 1;
    for(int i = 1; i <= n; ++i) {
        pre[i] = pre[i - 1] + a[i];
        L[i] = mp[pre[i]];
        ++mp[pre[i]];
    }
    mp.clear();
    mp[0] = 1;
    for(int i = n; i >= 1; --i) {
        suf[i] = suf[i + 1] + a[i];
        R[i] = mp[suf[i]];
        ++mp[suf[i]];
    }
    long long res = 0;
    for(int i = 1; i <= n; ++i) {
        int j = pos[{pre[i], suf[i]}];
        res += 1LL * (L[i] - L[j]) * R[i];
        pos[{pre[i], suf[i]}] = i;
    }
    cout << res;
}

int main() {   // sửa: bản gốc thiếu kiểu int (g++ báo lỗi)
    fre();
    read();
    solve();
}
