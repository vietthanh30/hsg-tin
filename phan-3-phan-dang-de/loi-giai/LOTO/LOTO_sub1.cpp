// LOTO - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 17: code ct+
#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int task, M, K, C;
    cin >> task;
    cin >> M >> K >> C;

    set<int> all, fk, fk1;

    for (int i = 1; i <= M; i++) {
        int x;
        cin >> x;
        all.insert(x);

        if (i <= K)
            fk.insert(x);

        if (i < K)
            fk1.insert(x);
    }

    int J;
    cin >> J;

    int cnt[8] = {};
    map<int, int> fr;    // sửa: bản gốc chỉ làm nhiệm vụ 1; thêm đếm số lượt đăng ký cho nhiệm vụ 2

    while (J--) {
        int x = 0, y = 0, z = 0;

        for (int i = 0; i < K; i++) {
            int v;
            cin >> v;
            fr[v]++;

            if (fk1.count(v))
                x++;

            if (fk.count(v))
                y++;

            if (all.count(v))
                z++;
        }

        int g;

        if (y == K)
            g = 1;
        else if (z == K)
            g = 2;
        else if (x >= K - 1)
            g = 3;
        else if (y >= K - 1)
            g = 4;
        else if (z >= K - 1)
            g = 5;
        else if (z >= K - 2)
            g = 6;
        else
            g = 7;

        cnt[g]++;
    }

    if (task == 1)
        cout << cnt[C] << '\n';
    else {
        int mx = 0;
        for (auto it : fr)
            mx = max(mx, it.second);

        bool fst = true;
        for (auto it : fr) {
            if (it.second == mx) {
                if (!fst)
                    cout << ' ';
                cout << it.first;
                fst = false;
            }
        }
        cout << '\n';
    }

    return 0;
}
