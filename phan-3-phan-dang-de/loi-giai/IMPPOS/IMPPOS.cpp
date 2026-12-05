// IMPPOS - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 161: Code C++
#include<bits/stdc++.h>
using namespace std;
struct ct{
    long long x,y;
};
const int N=5e5+9;
ct q[N];
long long f[N],g[N],n,m,k,b[N],ans[N];
bool ss(ct a,ct b){
    if(a.x<b.x)return true;
    if(a.x>b.x)return false;
    if(a.y<b.y)return true;
    else return false;
}
int tim(long long x,int l,int r){
    int kq=0,mid;
    while(l<=r){
        mid=(l+r)/2;
        if(q[b[mid]].y<=x){
            kq=mid;
            l=mid+1;
        }
        else r=mid-1;
    }
    return b[kq];
}
int tim2(long long x,int l,int r){
    int kq=0,mid;
    while(l<=r){
        mid=(l+r)/2;
        if(q[b[mid]].y>=x){
            kq=mid;
            l=mid+1;
        }
        else r=mid-1;
    }
    return b[kq];
}
void giai(){
    cin>>n>>m>>k;
    for(int i=1;i<=k;i++)cin>>q[i].x>>q[i].y;
    ++k;
    q[k].x=q[k].y=1;
    ++k;
    q[k].x=n;
    q[k].y=m;
    sort(q+1,q+1+k,ss);
    //for(int i=1;i<=k;i++)cout<<q[i].x<<" "<<q[i].y<<endl;
    int r=1,t;
    b[1]=f[1]=1;
    //cout<<k<<endl;
    for(int i=2;i<=k;i++){
        //cout<<1<<endl;
        t=tim(q[i].y,1,f[r]);
        //cout<<q[i].y<<" "<<t<<" ";

        f[i]=f[t]+1;
        if(f[i]<=f[r]){
            if(q[b[f[i]]].y>=q[i].y)b[f[i]]=i;
        }
        else{
            b[f[i]]=i;
            r=i;
        }
        //cout<<f[i]<<endl;
    }
    //cout<<f[r]<<endl;
    memset(b,0,sizeof b);
    int r2=k;
    b[1]=k;
    g[k]=1;
    for(int i=k-1;i>=1;i--){
        t=tim2(q[i].y,1,g[r2]);
        g[i]=g[t]+1;
        //cout<<t<<" ";
        if(g[i]+f[i]-1==f[r])ans[f[i]]++;
        if(g[i]<=g[r2]){
            if(q[b[g[i]]].y<=q[i].y)b[g[i]]=i;
        }
        else{
            b[g[i]]=i;
            r2=i;
        }
        //cout<<g[i]<<" "<<f[i]<<endl;
    }
    int res=0;
    for(int i=2;i<=f[r];i++){
        if(ans[i]==1)res++;
    }
    cout<<res;
}
int main(){
    //freopen("vtqt.inp","r",stdin);
    //freopen("vtqt.out","w",stdout);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    giai();
}
