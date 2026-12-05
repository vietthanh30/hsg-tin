// DCB - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 193: code c++ 100
#include <bits/stdc++.h>
using namespace std;

#define ll long long
struct pt{
    ll gt, cs;
};
const int N=1e5+5;
int n, q, maxx;
int a[N];
ll b[N];    // sửa: bản gốc dùng int, số đoạn cân bằng chứa một phần tử tới ~n^2/4 = 2.5*10^9 tràn int
ll  g[N];
pt s[N];


void nhap(){
    cin>>n;
    for(int i=1;i<=n;++i) cin>>a[i];
}

bool ss(pt x,pt y){
    if(x.gt<y.gt) return true;
    if(x.gt>y.gt) return false;
    if(x.cs<y.cs) return true;
    return false;

}
void xuly()
{
    s[0].gt=0;s[0].cs=0;
    for(int i=1;i<=n;i++){
        s[i].gt=s[i-1].gt+a[i];
        s[i].cs=i;
    }
    sort(s,s+n+1,ss);

    // sửa: bản gốc duyệt mọi cặp trong cùng nhóm bằng vòng while(s[j].gt==s[i].gt) j--:
    // đọc ra ngoài mảng (j = -1) khi mọi tổng tiền tố bằng nhau, và O(n^2) khi dãy toàn 0.
    // Mỗi cặp (j, i) cùng nhóm cộng 1 tại cs_j + 1 và trừ 1 tại cs_i + 1, nên phần tử thứ k
    // trong nhóm (đã sort theo cs) được cộng (số phần tử sau nó) - (số phần tử trước nó). O(n).
    for(int i=0;i<=n;){
        int j=i;
        while(j<=n && s[j].gt==s[i].gt) j++;
        for(int k=i;k<j;k++) b[s[k].cs+1] += (j-1-k) - (k-i);
        i=j;
    }
    for(int i=1;i<=n;i++) b[i]=b[i-1]+b[i];
    for(int i=1;i<=n;i++) cout<<b[i]<<" ";

}



int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);

 //   freopen("b.inp", "r", stdin);
 //   freopen("b.out", "w", stdout);
    nhap();
    xuly();
}
