// HONSO - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 149: Code c++
#include<bits/stdc++.h>
using namespace std;
#define ll long long
// sửa: bản gốc dùng int (a*c tràn số khi các số tới 10^9) và so sánh bằng số thực.
// Bản sửa lưu phân số lớn nhất bt/bm (bm > 0) và so sánh chính xác bằng số nguyên.
ll bt,bm;
bool co=false;
ll a,b,c,a1,b1,c1;

// x/y > u/v ? (y, v > 0): so phần nguyên trước, rồi so phần dư (phần dư < 10^9 nên nhân không tràn)
bool lon_hon(ll x, ll y, ll u, ll v){
    ll q1=x/y, r1=x%y;
    if(r1<0) q1--, r1+=y;
    ll q2=u/v, r2=u%v;
    if(r2<0) q2--, r2+=v;
    if(q1!=q2) return q1>q2;
    return r1*v>r2*y;
}

void tinh(ll a, ll b, ll c){
    if(c==0) return;
    ll t=a*c+b, m=c;
    if(m<0) t=-t, m=-m;
    if(!co || lon_hon(t,m,bt,bm)){
        a1=a;b1=b;c1=c;
        bt=t;bm=m;co=true;
    }
}
int main(){

    cin>>a>>b>>c;
    tinh(a,b,c);
    tinh(a,c,b);
    tinh(b,a,c);
    tinh(b,c,a);
    tinh(c,a,b);
    tinh(c,b,a);
    if(!co) cout<<"-1";
    else cout<<a1<<" "<<b1<<" "<<c1;
}
