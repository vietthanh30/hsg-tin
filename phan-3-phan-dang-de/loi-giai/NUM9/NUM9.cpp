// NUM9 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 118: Code :
#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll n,a[100003],duong,am,b[23],res=-1e18,ck[23],p[23];
vector<ll> ok;
// 1 am*am*am
// 2 am*am*duong
// 3 duong*duong*am
// 4 duong*duong*duong
ll am_max[]={0,3,0,1,0},am_min[]={0,0,2,0,0};
ll duong_max[]={0,0,1,0,3},duong_min[]={0,0,0,2,0};
void hoanvi(ll i){
    if (i==10){
        ll c=ok[0]*ok[1]*ok[2]+ok[3]*ok[4]*ok[5]+ok[6]*ok[7]*ok[8];
        res=max(res,c);
        return;
    }
    for (int j=1;j<=9;j++){
        if (!ck[j]){
            ok.push_back(b[j]);
            ck[j]=1;
            hoanvi(i+1);
            ck[j]=0;
            ok.pop_back();
        }
    }
}

//Hàm dq(i, pos)
//Thử từng cách lấy số âm & dương trong 4 trường hợp.
//Chỉ lấy số nếu còn đủ số lượng.
//Chuyển sang bước hoán vị để tìm nhóm có tổng lớn nhất.

void dq(ll i,ll pos){
    if (i==4){
        ll AM_MAX,AM_MIN,DUONG_MAX,DUONG_MIN;
        AM_MAX=AM_MIN=DUONG_MAX=DUONG_MIN=0;
        for (int j=1;j<=4;j++){
            AM_MAX+=am_max[j]*p[j];
            AM_MIN+=am_min[j]*p[j];
            DUONG_MAX+=duong_max[j]*p[j];
            DUONG_MIN+=duong_min[j]*p[j];
        }
        if (AM_MIN+AM_MAX>am || DUONG_MIN+DUONG_MAX>duong) return;
        ll cnt=0;
        for (int j=1;j<=AM_MIN;j++) b[++cnt]=a[j];
        for (int j=1;j<=DUONG_MIN;j++) b[++cnt]=a[n-duong+j];
        for (int j=1;j<=AM_MAX;j++) b[++cnt]=a[n-duong-j+1];
        for (int j=1;j<=DUONG_MAX;j++) b[++cnt]=a[n-j+1];
        hoanvi(1);
        return;
    }
    for (int j=pos;j<=4;j++){
        p[j]++;
        dq(i+1,j);
        p[j]--;
    }
}
int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    //freopen("inp.inp.","r",stdin);
    //freopen("out.out","w",stdout);
    cin>>n;
    for (int i=1;i<=n;i++){
        cin>>a[i];
        if (a[i]>=0) duong++; else am++;
    }
    sort(a+1,a+1+n);
    dq(1,1);
    cout<<res;
    return 0;
}
