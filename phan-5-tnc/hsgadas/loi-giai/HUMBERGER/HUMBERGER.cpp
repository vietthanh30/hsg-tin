#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    // Đọc từng bộ dữ liệu đến hết file
    while (cin >> s) {
        ll co[3], gia[3], r;
        for (int i = 0; i < 3; i++)
            cin >> co[i];
        for (int i = 0; i < 3; i++)
            cin >> gia[i];
        cin >> r;

        // can[i]: số miếng mỗi loại cần cho một chiếc bánh
        ll can[3] = {0, 0, 0};
        for (char c : s)
            if (c == 'B')
                can[0]++;
            else if (c == 'X')
                can[1]++;
            else
                can[2]++;

        // Đủ tiền làm x chiếc bánh không? So sánh bằng phép chia để không tràn số
        auto ok = [&](ll x) {
            ll tien = r;
            for (int i = 0; i < 3; i++) {
                ll mua = max(0LL, can[i] * x - co[i]);
                if (mua > tien / gia[i])
                    return false;
                tien -= mua * gia[i];
            }
            return true;
        };

        // Chặt nhị phân số bánh: có sẵn tối đa 10^9 miếng, mua thêm tối đa 10^12 miếng
        ll l = 0, h = 2e12;
        while (l < h) {
            ll mid = (l + h + 1) / 2;
            if (ok(mid))
                l = mid;
            else
                h = mid - 1;
        }

        cout << l << '\n';
    }
    return 0;
}
