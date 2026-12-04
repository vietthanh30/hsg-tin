#include <bits/stdc++.h>
using namespace std;

const int MAX = 1000000;

int cnt[MAX + 1];    // cnt[v] = số lần v xuất hiện

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        cnt[x]++;
    }

    // d lớn nhất có ít nhất 2 bội trong mảng là đáp án
    for (int d = MAX; d >= 1; d--) {
        int dem = 0;

        for (int v = d; v <= MAX && dem < 2; v += d)
            dem += cnt[v];

        if (dem >= 2) {
            cout << d << '\n';
            return 0;
        }
    }

    return 0;
}
