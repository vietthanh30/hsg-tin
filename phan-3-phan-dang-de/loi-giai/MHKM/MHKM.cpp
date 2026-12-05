// MHKM - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 209: code c++
#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
const int INF = 1e9;
const int N = 5e2 + 2;
const int M = 5e4 + 2;

int dp[502][50001];    // sửa: thêm một hàng cho dp[n + 1]
int val[N][M] , ans[N];
int n , m;
int x[N] , y[N] , z[N];
void readip(){
    cin >> n >> m;
    for(int i=1;i<=n;i++) cin >> x[i] >> y[i] >> z[i];
}

// sửa: bản gốc QHĐ từ mặt hàng 1 tới n rồi truy vết từ n về 1, chọn u nhỏ nhất ở mỗi bước,
// nên khi có nhiều cách cùng tổng giá trị lớn nhất thì không ra cách "mặt hàng chỉ số nhỏ được mua nhiều nhất".
// Bản sửa QHĐ ngược: dp[i][j] = giá trị lớn nhất khi chỉ mua các mặt hàng i..n với số tiền <= j,
// val[i][j] = số lượng LỚN NHẤT của mặt hàng i đạt giá trị đó; truy vết từ mặt hàng 1 tới n.
void solve(){
    for(int i=n;i>=1;i--){
        for(int j=0;j<=m;j++){
            for(int u=0;u<=min(z[i],j/x[i]);u++){
                if (dp[i][j] <= dp[i+1][j - (u * x[i])] + u * y[i]){
                    dp[i][j] = dp[i+1][j - (u * x[i])] + u * y[i];
                    val[i][j] = u;
                }
            }
        }
    }
    cout << dp[1][m] <<endl;
    int j = m;
    for(int i=1;i<=n;i++){
        ans[i] = val[i][j];
        j -= val[i][j] * x[i];
    }
    for(int i=1;i<=n;i++) cout << ans[i] <<endl;
}

int main(){
    ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    readip();
    solve();
}
