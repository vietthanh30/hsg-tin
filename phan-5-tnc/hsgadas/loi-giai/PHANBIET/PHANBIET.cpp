#include <bits/stdc++.h>
using namespace std;

const int N = 1e4 + 5;
bool da[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    // Giữ lại lần xuất hiện đầu tiên của mỗi giá trị
    vector<int> kq;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        if (!da[x]) {
            da[x] = true;
            kq.push_back(x);
        }
    }

    cout << kq.size() << '\n';
    for (int i = 0; i < (int)kq.size(); i++)
        cout << kq[i] << ' ';
    cout << '\n';
    return 0;
}
