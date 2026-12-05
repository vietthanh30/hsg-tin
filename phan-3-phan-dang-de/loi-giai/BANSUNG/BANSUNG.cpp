// BANSUNG - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 64: code
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int N;
long long K;
vector<ll> A;

/*
Kiểm tra với sức công phá X, có thể phá hết bia với <= K phát hay không
*/
bool check(ll X) {
    vector<ll> diff(N + 3, 0);    // difference array
    ll curDamage = 0;
    ll shots = 0;

    // phạm vi ảnh hưởng tối đa
    ll d = sqrt((long double)(X - 1));

    for (int i = 1; i <= N; i++) {
        curDamage += diff[i];

        ll remain = A[i] - curDamage;
        if (remain > 0) {
            // cần thêm số phát để phá bia i
            ll need = (remain + X - 1) / X;
            shots += need;
            if (shots > K) return false;

            // cập nhật sát thương
            curDamage += need * X;
            int r = min((ll)N, i + d);
            diff[r + 1] -= need * X;

            // trừ phần (j-i)^2
            for (ll t = 1; t <= d && i + t <= N; t++) {
                ll dec = need * (t * t);
                diff[i + t] -= dec;
                diff[i + t + 1] += dec;
            }
        }
    }
    return shots <= K;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> K;
    A.assign(N + 1, 0);
    for (int i = 1; i <= N; i++) cin >> A[i];

    ll left = 1, right = 1;
    for (int i = 1; i <= N; i++)
        right = max(right, A[i]);
    right += (ll)N * N;

    ll ans = right;
    while (left <= right) {
        ll mid = (left + right) / 2;
        if (check(mid)) {
            ans = mid;
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }

    cout << ans << "\n";
    return 0;
}
