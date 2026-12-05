// XCLN - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 224: code C++ mẫu
#include <bits/stdc++.h>
using namespace std;

string a, b;
int n, m;
int f[1005][1005];
int x, y;
string res = "";
void nhap()
{
    getline(cin,a);
    getline(cin,b);
    n = a.size();
    m = b.size();
    a = ' ' + a;
    b = ' ' + b;
}

// sửa: bỏ các chữ số 0 ở đầu (còn ít nhất một chữ số) để so sánh và in đúng giá trị số
string bo_0(string s)
{
    int p=0;
    while(p+1<(int)s.size() && s[p]=='0') p++;
    return s.substr(p);
}

bool ss(string x,string y)
{
    while(x.size()<y.size()) x="0"+x;
    while(y.size()<x.size()) y="0"+y;
    if(x>y) return true;
    else return false;
}
void giai(){
    for (int i=1;i<=n;i++)
    {
        for (int j=1;j<=m;j++)
        {
            if(a[i]==b[j]&&'0'<=a[i]&&a[i]<='9')
                f[i][j]=f[i-1][j-1]+1;
            // sửa: bản gốc dựng xâu ở mọi ô (i, j), tới O(n^3) phép khi hai xâu toàn chữ số;
            // chỉ dựng khi đoạn chung không kéo dài thêm được (đoạn dài hơn thì giá trị không nhỏ hơn)
            if(f[i][j]==0) continue;
            if(i<n && j<m && a[i+1]==b[j+1] && '0'<=a[i+1] && a[i+1]<='9') continue;
            string s="";
            for(int k=1;k<=f[i][j];k++)
            {
                s=a[i+1-k]+s;
            }
            s=bo_0(s);    // sửa: bỏ số 0 ở đầu
            //cout<<i<<" "<<j<<" "<<s<<endl;

            if (res=="" || ss(s,res)==true)    // sửa: bản gốc không nhận được xâu "0" khi res còn rỗng
            {
                res = s;
            }
        }
    }
    if(res=="") cout<<-1<<endl;    // sửa: không có xâu chung toàn chữ số thì in -1
    else cout<<res<<endl;
  //  cout<<x+1<<" "<<y+1;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
  // freopen("cau3.inp", "r", stdin);
 //  freopen("cau3.out", "w", stdout);
    nhap();
    giai();
}
