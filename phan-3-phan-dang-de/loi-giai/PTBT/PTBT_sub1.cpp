// PTBT - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 45: code c++
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        static pair<int, int> a[1000005];    // sửa: thêm static (mảng lớn trong main tràn stack)

        for (int i = 1; i <= n; i++)
            cin >> a[i].first >> a[i].second;

        sort(a + 1, a + n + 1);

        int ans = n;

        for (int m = 1; m <= n; m++) {
            bool ok = true;
            static bool used[1000005];    // sửa: thêm static và xoá mảng mỗi lần thử m
            fill(used, used + n + 1, false);

            for (int t = 1; t <= 10 && ok; t++) {    // sửa: bản gốc t <= n (thời điểm chạy tới b_i <= 10)
                for (int z = 0; z < m; z++) {
                    int id = -1;

                    for (int i = 1; i <= n; i++) {    // sửa: bản gốc i <= 10 (xét cả phần tử ngoài dãy)
                        if (!used[i] &&
                            a[i].first <= t &&
                            (id == -1 || a[i].second < a[id].second)) {
                            id = i;
                        }
                    }

                    if (id == -1)
                        break;

                    if (a[id].second < t) {
                        ok = false;
                        break;
                    }

                    used[id] = true;
                }
            }

            for (int i = 1; i <= n; i++) {
                if (!used[i])
                    ok = false;
            }

            if (ok) {
                ans = m;
                break;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}
