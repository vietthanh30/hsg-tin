// ROBOT4 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 130: Code:
#include<bits/stdc++.h>
using namespace std;
const int N = 1e3 + 3; // N is the maximum size of the grid
const int M = 1e5 + 5; // M is a larger number, potentially for queries
const int mode = 1e9+7;

int n, m, q, k;
int a[N][N]; // The grid
vector<int> pos; // To store values mod k
vector<int> dp[N * N]; // DP array to store indices
int f[N * N]; // To store LIS results

void solve() {
    cin >> n >> m >> q >> k;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) cin >> a[i][j];
    }

    // Step 1: Fill pos array with a[i][j] % k
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            pos.push_back(a[i][j] % k);
        }
    }

    // Step 2: Sort the pos array
    //sort(all(pos));
    sort(pos.begin(),pos.end());

    // Step 3: Fill dp with positions of mod values
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            int x = lower_bound(pos.begin(),pos.end(), a[i][j] % k) - pos.begin();
            dp[x].push_back(j); // Store the column index
        }
    }

    // Step 4: Calculate LIS for each mod value's position
    for (int i = 0; i < pos.size(); i++) {
        vector<int> tmp; // Temporary storage for LIS
        for (int x: dp[i]) {
            if (tmp.empty()) {
                tmp.push_back(x);
            } else {
                int p = upper_bound(tmp.begin(), tmp.end(), x) - tmp.begin();
                if (p < tmp.size()) {
                    tmp[p] = x;
                } else {
                    tmp.push_back(x);
                }
            }
        }
        f[i] = tmp.size(); // Store the LIS length for this mod value
    }

    // Step 5: Answer queries
    while (q--) {
        int x;
        cin >> x;
        int p = lower_bound(pos.begin(), pos.end(), x) - pos.begin();
        if (p < pos.size() && pos[p] == x) {
            cout << f[p] << endl; // Output the LIS length for this query
        } else {
            cout << 0 << endl; // No valid subsequence found
        }
    }
}



signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
   // file();
    solve();
    return 0;
}
