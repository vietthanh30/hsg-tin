// DD - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 146: Code:, https://www.ideone.com/NMOpZN
#include<bits/stdc++.h>
using namespace std;

const int A = 100005, B = 320;
int n, a[A], Lmax[A], Lmin[A], seg[B][A], sz, L[B], R[B], pre_max[A], pre_min[A], lazy[B], b[A], len, pre[A];

void read() {
    cin >> n;
    for(int i = 1; i <= n; ++i)
        cin >> a[i];
}

void update(const int &u, const int &v) {
    int pos = min((u + sz - 1) / sz, sz);
    for(int i = 1; i < pos; ++i)
        lazy[i] += v;
    for(int i = L[pos]; i <= u; ++i) {
        --seg[pos][b[i]];
        b[i] += v;
        ++seg[pos][b[i]];
    }
}

int get(const int &l, const int &r) {
    int posl = min((l + sz - 1) / sz, sz);
    int posr = min((r + sz - 1) / sz, sz);
    int res = 0;
    if(posl == posr) {
        for(int i = l; i <= r; ++i)
            if(b[i] + lazy[posl] == r)
                ++res;
        return res;
    }
    for(int i = posl + 1; i < posr; ++i)
        if(lazy[i] <= r)
            res += seg[i][r - lazy[i]];
    for(int i = l; i <= R[posl]; ++i)
        if(b[i] + lazy[posl] == r)
            ++res;
    for(int i = L[posr]; i <= r; ++i)
        if(b[i] + lazy[posr] == r)
            ++res;
    return res;
}

void solve() {
    sz = sqrt(n);
    for(int i = 1; i <= sz; ++i) {
        L[i] = R[i - 1] + 1;
        R[i] = L[i] + sz - 1;
    }
    R[sz] = n;
    for(int i = 1; i <= sz; ++i)
        for(int j = L[i]; j <= R[i]; ++j) {
            b[j] = j;
            ++seg[i][j];
        }
    long long res = 0;
    int l = 1;
    for(int i = 1; i <= n; ++i) {
        Lmax[i] = i - 1;
        while(Lmax[i] >= 1 && a[i] >= a[Lmax[i]]) {
            Lmax[i] = Lmax[Lmax[i]];
            update(Lmax[i], - pre_max[Lmax[i]]);
            pre_max[Lmax[i]] = 0;
        }
        if(Lmax[i] >= 1) {
            update(Lmax[i], a[Lmax[i]] - a[i]);
            pre_max[Lmax[i]] = a[Lmax[i]] - a[i];
        }
        Lmin[i] = i - 1;
        while(Lmin[i] >= 1 && a[i] <= a[Lmin[i]]) {
            Lmin[i] = Lmin[Lmin[i]];
            update(Lmin[i], - pre_min[Lmin[i]]);
            pre_min[Lmin[i]] = 0;
        }
        if(Lmin[i] >= 1) {
            update(Lmin[i], a[i] - a[Lmin[i]]);
            pre_min[Lmin[i]] = a[i] - a[Lmin[i]];
        }
        l = max(l, pre[a[i]] + 1);
        pre[a[i]] = i;
        res += get(l, i);
    }
    cout << res;
}

int main() {   // sửa: bản gốc thiếu kiểu int (g++ báo lỗi)
    ios_base::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
   // freopen("DD.inp", "r", stdin);
   // freopen("DD.out", "w", stdout);
    read();
    solve();
}
