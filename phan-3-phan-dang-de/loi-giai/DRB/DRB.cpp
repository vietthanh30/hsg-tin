// DRB - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 165: Code C++
#include <bits/stdc++.h>
using namespace std;

int s1,v1,s2,v2;

void giai(){
    if(v1==v2){
        cout<<"-1";return;
    }
    // sửa: bản gốc dùng float (khoảng 7 chữ số chính xác) nên sai khi số tới 10^9 -> tính bằng số nguyên
    long long a=s2-s1, b=v1-v2;
    if(a*b<0) cout<<-1;
    else cout<<a/b;
}
int main()
{
  //  freopen("b.inp","r",stdin);
   // freopen("b.out","w",stdout);
    cin>>s1>>v1>>s2>>v2;
    giai();
}
