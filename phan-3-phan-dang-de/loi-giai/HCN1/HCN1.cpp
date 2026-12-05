// HCN1 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 172: Code, sub3
#include <bits/stdc++.h>
using namespace std;

int n, m, k;
vector<pair<int,int>> X(1005);
int pre[1005], nxt[1005];   // lien ket truoc & sau
int H[1005];                // dong cua tung X sau khi sort
vector<int> col[10005];     // col[c] = cac X o cot c

void solve() {

    sort(X.begin(), X.begin() + k);

    // luu theo cot + luu dong
    for (int i = 0; i < k; i++) {
        int r = X[i].first;
        int c = X[i].second;
        col[c].push_back(i + 1);
        H[i + 1] = r;
    }

    H[0] = 0;
    H[k + 1] = n + 1;

    int ans = 0;
    set<int> st;   // chua cac X theo thu tu dong

    // duyet cot trai
    for (int L = m; L >= 1; L--) {

        // them X o cot L
        for (int id : col[L]) st.insert(id);

        // neu cot L-1 khong co X thi bo qua
        if (L > 1 && col[L - 1].empty()) continue;

        // tao danh sach lien ket ban dau
        int last = 0, mh = 0;   // mh = max height
        for (int id : st) {
            nxt[last] = id;
            pre[id] = last;
            last = id;
        }
        pre[k + 1] = last;
        nxt[last] = k + 1;
        nxt[k + 1] = k + 1;

        // tinh chieu cao toi da voi mot X
        for (int id : st) {
            int u = pre[id], v = nxt[id];
            if (H[u] != H[id] && H[v] != H[id])
                mh = max(mh, H[v] - H[u] - 1);
        }

        // duyet cot phai
        for (int R = m; R >= L; R--) {

            int w = R - L + 1;   // chieu rong

            // neu ton tai X trong khoang -> co the tao hcn chua dung 1 X
            if (nxt[0] != k + 1)
                ans = max(ans, mh * w);

            // xoa X o cot R de di sang cot R-1
            auto &v = col[R];
            for (int p = 0; p < (int)v.size(); ) {

                int id = v[p];
                int u = pre[id];
                int x = id;
                int q = p;

                // xoa cac id trung nhau lien tiep
                while (q < (int)v.size() && v[q] == x) {
                    q++;
                    x = nxt[x];
                }
                p = q;

                // noi lai danh sach
                pre[x] = u;
                nxt[u] = x;

                // cap nhat mh tai vi tri moi noi
                int a = u, b = x, c = nxt[x];

                if (H[a] != H[b] && H[c] != H[b])
                    mh = max(mh, H[c] - H[a] - 1);

                if (H[pre[a]] != H[a] && H[b] != H[a])
                    mh = max(mh, H[b] - H[pre[a]] - 1);
            }
        }
    }

    cout<< ans;
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // freopen("HCN.INP", "r", stdin);
    // freopen("HCN.OUT", "w", stdout);

    cin >> n >> m >> k;
    for (int i = 0; i < k; i++) cin >> X[i].first >> X[i].second;

    solve() ;
    return 0;
}
