// TONGCHEO1 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 112: code
#include <bits/stdc++.h>
using namespace std;

long long n,q,x,y,sd,sc,ssh,s1,s2,kc,m=1e9+7;

void giai(){
    cin>>x>>y;
    if(x>=y){
        sd=1+(x-y)*n;
        ssh=n-(x-y);

    }
    else{
        sd=y-x+1;
        ssh=n-(y-x);
    }
    sc=sd+(ssh-1)*(n+1);
    if(ssh%2==0)  s1=(((sd+sc)%m)*((ssh/2)%m))%m;
    else s1=((((sd+sc)/2)%m)*(ssh%m))%m;
    //s1=(((sd+sc)%m)*(ssh%m))%m/2;
  //  cout<<sd<<' '<<sc<<' '<<s1<<endl;
    kc=n-1;
    if(x+y<=n+1){
        sd=x+y-1;
        ssh=sd;
    }
    else{
        sd=(x+y-n)*n;
        ssh=2*n+1-(x+y);
    }
    sc=sd+(ssh-1)*kc;
    if(ssh%2==0)  s2=(((sd+sc)%m)*((ssh/2)%m))%m;
    else s2=((((sd+sc)/2)%m)*(ssh%m))%m;
   // s2=(((sd+sc)%m)*(ssh%m))%m/2;
  //  cout<<sd<<' '<<sc<<' '<<s2<<endl;
  //  cout<<(x-1)*n+y<<endl;
    cout<<(s1+s2-((x-1)*n+y)%m+m)%m<<endl;

}


int main() {
    cin>>n>>q;
    for(int i=1;i<=q;i++){
        giai();
    }
}
