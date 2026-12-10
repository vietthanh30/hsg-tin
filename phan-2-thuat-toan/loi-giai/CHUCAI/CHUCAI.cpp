// CHUCAI - code trong "Cẩm nang thuật toán" (Phần 2, 04-mang-dem-map), bỏ freopen
#include <bits/stdc++.h>
using namespace std;

int d[100]; // d[0], d[1], …, d[99]

string s;

int main(){
    cin>>s;
    for(int i=0;i<s.size();i++)
          if('A'<=s[i]&& s[i]<='Z') d[s[i]]++;
    for(int i='A';i<='Z';i++)
          if (d[i]>0)
               cout << char(i) << " " << d[i] << endl;
    // sửa: bỏ dấu } thừa
}
