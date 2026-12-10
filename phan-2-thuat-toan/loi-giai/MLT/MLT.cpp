// MLT - code trong "Cẩm nang thuật toán" (Phần 2, 13-loang), bỏ freopen
#include <bits/stdc++.h>
using namespace std;
int n, m, a[1001][1001],smax=0, xmax, ymax;
int h[4]={-1,0,1,0};
int c[4]={0,1,0,-1};

void nhap(){
    cin>>n>>m;
    for (int i=1; i<=n; i++){
        for (int j=1; j<=m; j++) cin>>a[i][j];

    }
}
void loang(int x,int y){
    int s=0,xx,yy;
    queue<int> qx,qy;
    qx.push(x);qy.push(y);a[x][y]=2;
    while (!qx.empty()){
        xx=qx.front();
        yy=qy.front();
        qx.pop();qy.pop();s++;
       // cout<<xx<<" "<<yy<<" "<<s<<endl;
        for(int i=0;i<=3;i++)
            if (a[xx+h[i]][yy+c[i]] == 0){
                qx.push(xx+h[i]);qy.push(yy+c[i]);
                a[xx+h[i]][yy+c[i]] = 2;
            }
    }
    if (s > smax){
        smax = s;
        xmax = x;
        ymax = y;
    }
}
void giai(){
    for (int i=0; i<=n; i++) {a[i][0] = -1; a[i][m+1] = -1;}
    for (int j=0; j<=m; j++) {a[0][j] = -1; a[n+1][j] = -1;}
    int d=0;
    for (int i=1; i<=n; i++){
        for (int j=1; j<=m; j++){
            if (a[i][j] == 0){
                d++;
                loang(i,j);
            }
        }
    }
    cout << d << endl << smax << endl << xmax << " " << ymax << endl;
}
int main(){
    nhap();
    giai();
}
