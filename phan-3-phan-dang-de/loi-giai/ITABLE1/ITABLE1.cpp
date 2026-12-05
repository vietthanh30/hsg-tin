// ITABLE1 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 187: code C++ mau
#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int mm = 5e3+5;
int n,t,q;
int c[mm][mm], h[mm][mm];

void nhap()
{
    //scanf("%d %d",&n,&t);
    cin>>n>>t;
    for(int i=1; i<=t; i++)
    {
        int k, rc, x, y;
        //scanf("%d %d %d %d",&k,&rc,&x,&y);
        cin>>k>>rc>>x>>y;
        if(k==1)
        {
            h[rc][x]++; h[rc][y+2]++;
            if((y-x+1)%2==1)
                h[rc][x+(y-x+1)/2+1]-=2;
            else
            {
                h[rc][x+(y-x+1)/2]--;
                h[rc][x+(y-x+1)/2+1]--;
            }
        }
        else
        {
            c[x][rc]++; c[y+2][rc]++;
            if((y-x+1)%2==1)
                c[x+(y-x+1)/2+1][rc]-=2;
            else
            {
                c[x+(y-x+1)/2][rc]--;
                c[x+(y-x+1)/2+1][rc]--;
            }
        }
    }
}
void update()
{
    for(int i=1;i<=n+2;i++)
        for(int j=1;j<=n+2;j++)
            h[i][j]+=h[i][j-1],c[i][j]+=c[i-1][j];
}
void xuli()
{
    int q,x,y;
    cin>>q;
    for(int i=1;i<=q;i++)
    {
        cin>>x>>y;
        cout<<h[x][y]+c[x][y]<<endl;
    }

}

int main()
{
   // freopen("itable.inp","r",stdin);
   // freopen("itable.out","w",stdout);
    nhap();
    update();
    update();
    xuli();
}
