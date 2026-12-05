// ARN - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 166: Code C++
#include <bits/stdc++.h>
using namespace std;

string s,x;

void giai(){
    int d=0;
    while(s.find(x)!=-1){
        int k = s.find(x);
        d++;
        s.replace(0,k+x.size(),"");
    }
    cout << d;


}
int main()
{
    cin>>s;
    cin>>x;
    giai();
}
