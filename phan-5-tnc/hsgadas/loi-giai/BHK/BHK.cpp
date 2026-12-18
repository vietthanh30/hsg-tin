#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    // Sinh các số chỉ gồm chữ số 0, 2, 7 theo thứ tự tăng dần: ds[i] sinh ra ds[i] * 10 + {0, 2, 7}
    // Số 10^9 chứa chữ số 1 nên chỉ cần xét các số có không quá 9 chữ số
    vector<int> ds = {2, 7};
    for (int i = 0; i < (int)ds.size(); i++) {
        int x = ds[i];
        // S chia hết cho n và S > 0 thì S >= n
        if (x % n == 0) {
            cout << x << '\n';
            return 0;
        }
        if (x < 100000000)
            for (int c : {0, 2, 7})
                ds.push_back(x * 10 + c);
    }

    cout << 0 << '\n';
    return 0;
}
