#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
int s[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, d;
    cin >> n >> d;
    for (int i = 1; i <= n; i++)
        cin >> s[i];

    // Sắp xếp rồi ghép hai chiếc kề nhau nếu được, không được thì bỏ chiếc nhỏ hơn
    sort(s + 1, s + n + 1);
    int ans = 0, i = 1;
    while (i < n)
        if (s[i + 1] - s[i] <= d) {
            ans++;
            i += 2;
        } else
            i++;

    cout << ans << '\n';
    return 0;
}
