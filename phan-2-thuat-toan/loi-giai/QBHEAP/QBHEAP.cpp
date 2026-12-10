// QBHEAP - code trong "Cẩm nang thuật toán" (Phần 2, 14-ctdl-nang-cao), bỏ freopen
#include<bits/stdc++.h>
using namespace std;

priority_queue <int> a;

long long res[100000];

int d=0;
char dau;
string s;
long long num=0;
long long xau_thanh_so(string s)
{
    long long x=0;
    int n=s.length();
    for(int i=1;i<=s.length()-1;i++)
    {
        x=x*10+int(s[i])-48;
    }
    return x;
}
void xuli()
{
    dau=s[0];
    if(dau=='+')
    {
        if(a.size()>=15000) return;
        long long x=xau_thanh_so(s);
        a.push(x);
    }
    else if (!a.empty())
    {
        num = a.top();
        while (!a.empty() && a.top()==num)
            a.pop();
    }
}
void xuat()
{
    int d = 0;
    while (!a.empty())
    {
        d++;
        res[d] = a.top();
        while (!a.empty() && a.top()==res[d])
            a.pop();
    }
    cout << d << endl;
    for (int i = 1; i <= d; i++)
        cout << res[i] << endl;

}
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
  //  freopen("QBHEAP.inp","r",stdin);//
//    freopen("QBHEAP.out","w",stdout);
    while (cin>>s)
    {
        xuli();
    }
    xuat();

}
