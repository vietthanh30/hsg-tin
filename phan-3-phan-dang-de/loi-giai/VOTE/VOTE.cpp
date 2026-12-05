// VOTE - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 180: Code C++
#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int mm = 5e3+5;
int n,ma=0;
int d[mm];
char a[mm][mm];
char o[100005];

void nhap()
{
    scanf("%d\n",&n);
    for(int i=1;i<=n;i++,scanf("\n"))
        for(int j=1;j<=n;j++)
        {
            // sửa: bản gốc đọc từng ký tự ("%c ") nên lệch cột khi ô không hợp lệ dài nhiều ký tự (vd "XX");
            // đọc từng ô bằng "%s", chỉ ô đúng bằng "X" mới là phiếu hợp lệ
            scanf("%100000s",o);
            a[i][j]=(strcmp(o,"X")==0 ? 'X' : '0');
            if(a[i][j]=='X') d[j]++, ma=max(ma,d[j]);
        }
}
void xuli()
{
    int r=0;
    for(int i=1;i<=n;i++)
        if(d[i]==ma)
            r++;
    printf("%d %d\n",r,ma);
    for(int i=1;i<=n;i++)
        if(d[i]==ma)
            printf("%d ",i);
}

int main()
{
    // freopen("vote.inp","r",stdin);
    // freopen("vote.out","w",stdout);
    nhap();
    xuli();
}
