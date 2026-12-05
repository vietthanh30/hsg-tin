// MUAHANG - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 103: code full
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int INF = 1e18;
const int MAX_N = 100005;

int n, m;
int a[MAX_N], t[MAX_N], dp[MAX_N];
vector<int> pos[MAX_N]; // pos[i] lưu danh sách quầy bán sản phẩm i

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        pos[a[i]].push_back(i); // Lưu vị trí của các quầy hàng bán sản phẩm i
    }
    for (int i = 1; i <= n; i++) {
        cin >> t[i];
        dp[i] = INF; // Khởi tạo thời gian mua hàng tối thiểu ban đầu là oo
    }
    int ans = INF; // Biến lưu kết quả thời gian nhỏ nhất
    // Bắt đầu duyệt từng sản phẩm từ 1 đến M để tìm cách mua tối ưu
    for (int i = 1; i <= m; i++) {
        // Nếu là sản phẩm đầu tiên, ta chỉ cần lấy thời gian mua hàng tại quầy bán nó nhỏ nhất
        if (i == 1) {
            for (int j : pos[i]) {
                dp[j] = t[j]; // Thời gian mua hàng tại quầy j của sản phẩm 1
                // Nếu chỉ có 1 sản phẩm, cập nhật đáp án
                if (i == m) ans = min(ans, dp[j]);
            }
            continue; // Chuyển sang sản phẩm tiếp theo
        }

        // Cập nhật thời gian mua sản phẩm i dựa vào sản phẩm i-1 trước đó
        for (int j : pos[i]) {
            for (int k : pos[i - 1]) {
                dp[j] = min(dp[j], t[j] + dp[k] + abs(j - k));
                // Nếu là sản phẩm cuối, cập nhật đáp án
                if (i == m) ans = min(ans, dp[j]);
            }
        }
    }

    // Xuất kết quả
    cout << ans << endl;
}
