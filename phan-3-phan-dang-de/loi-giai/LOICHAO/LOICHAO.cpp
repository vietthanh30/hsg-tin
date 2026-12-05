// LOICHAO - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 74: Code
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 2e5 + 5;

int n;
ll a[N], t[N];
int pj[N], ni[N], psi[N], nsj[N];
ll ans[N];

struct SegTree {
    int sz;
    vector<ll> st;

    SegTree(int n = 0) {
        init(n);
    }

    void init(int n) {
        sz = 1;
        while (sz < n) sz <<= 1;
        st.assign(2 * sz, 0);
    }

    void clear() {
        fill(st.begin(), st.end(), 0);
    }

    void update(int p, ll v) {
        p += sz - 1;
        st[p] += v;
        for (p >>= 1; p; p >>= 1) {
            st[p] = st[p << 1] + st[p << 1 | 1];
        }
    }

    ll query(int l, int r) {
        if (l > r) return 0;
        l += sz - 1; r += sz - 1;
        ll res = 0;
        while (l <= r) {
            if (l & 1) res += st[l++];
            if (!(r & 1)) res += st[r--];
            l >>= 1; r >>= 1;
        }
        return res;
    }
};

vector<int> pos, neg;
vector<ll> compp, compn;

// floor(x / y)
ll flo(ll x, ll y) {
    return (ll)floor(x * 1.0 / y);
}

// x - floor(x/y)*y (phần dư nguyên dương)
ll modReal(ll x, ll y) {
    return x - flo(x, y) * y;
}

#define Find(vec, v) (int)(lower_bound(vec.begin(), vec.end(), (v)) - vec.begin() + 1)

void Read() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        t[i] = abs(a[i]);
        compp.push_back(modReal(i, n));
        compp.push_back(modReal(2 * t[i] + i, n));
        compn.push_back(modReal(-i, n));
        compn.push_back(modReal(2 * t[i] - i, n));
        if (a[i] > 0) pos.push_back(i);
        else neg.push_back(i);
    }

    sort(compp.begin(), compp.end());
    compp.erase(unique(compp.begin(), compp.end()), compp.end());
    sort(compn.begin(), compn.end());
    compn.erase(unique(compn.begin(), compn.end()), compn.end());

    for (int i = 1; i <= n; i++) {
        pj[i] = Find(compp, modReal(i, n));
        ni[i] = Find(compn, modReal(-i, n));
        psi[i] = Find(compp, modReal(2 * t[i] + i, n));
        nsj[i] = Find(compn, modReal(2 * t[i] - i, n));
    }
}

void Solve() {
    SegTree f(compp.size() + 5), g(compn.size() + 5);

    // --- 1. pos nhận từ neg ---
    sort(pos.begin(), pos.end(), [&](int x, int y){ return t[x] > t[y]; });
    sort(neg.begin(), neg.end(), [&](int x, int y){ return t[x] > t[y]; });
    int idj = 0; ll sumj = 0, cntj = 0;
    for (int i : pos) {
        while (idj < (int)neg.size() && t[neg[idj]] > t[i]) {
            int j = neg[idj++];
            cntj++;
            sumj += flo(j, n);
            f.update(pj[j], 1);
        }
        ans[i] += flo(2 * t[i] + i, n) * cntj - sumj - f.query(psi[i] + 1, f.sz);
    }

    // --- 2. neg nhận từ pos ---
    int idi = 0; ll sumi = 0, cnti = 0;
    for (int j : neg) {
        while (idi < (int)pos.size() && t[pos[idi]] >= t[j]) {
            int i = pos[idi++];
            cnti++;
            sumi += flo(-i, n);
            g.update(ni[i], 1);
        }
        ans[j] += flo(2 * t[j] - j, n) * cnti - sumi - g.query(nsj[j] + 1, g.sz);
    }

    // --- 3. pos nhận từ neg (t[i] >= t[j]) ---
    g.clear(); idj = 0; sumj = 0; cntj = 0;
    sort(pos.begin(), pos.end(), [&](int x, int y){ return t[x] < t[y]; });
    sort(neg.begin(), neg.end(), [&](int x, int y){ return t[x] < t[y]; });
    for (int i : pos) {
        while (idj < (int)neg.size() && t[neg[idj]] <= t[i]) {
            int j = neg[idj++];
            cntj++;
            sumj += flo(2 * t[j] - j, n);
            g.update(nsj[j], 1);
        }
        ans[i] += sumj - flo(-i, n) * cntj - g.query(1, ni[i] - 1);
    }

    // --- 4. neg nhận từ pos (t[i] < t[j]) ---
    f.clear(); idi = 0; sumi = 0; cnti = 0;
    for (int j : neg) {
        while (idi < (int)pos.size() && t[pos[idi]] < t[j]) {
            int i = pos[idi++];
            cnti++;
            sumi += flo(2 * t[i] + i, n);
            f.update(psi[i], 1);
        }
        ans[j] += sumi - flo(j, n) * cnti - f.query(1, pj[j] - 1);
    }

    // --- 5. so sánh chỉ số ---
    sort(pos.begin(), pos.end());
    sort(neg.begin(), neg.end());
    for (int i : pos) ans[i] += neg.end() - upper_bound(neg.begin(), neg.end(), i);
    for (int j : neg) ans[j] += lower_bound(pos.begin(), pos.end(), j) - pos.begin();

    // --- Output ---
    for (int i = 1; i <= n; i++) cout << ans[i] << "\n";
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    Read();
    Solve();
    return 0;
}
