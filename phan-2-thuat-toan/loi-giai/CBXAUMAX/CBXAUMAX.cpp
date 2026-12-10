// CBXAUMAX - code trong "Cẩm nang thuật toán" (Phần 2, 01-ky-thuat-can-luu-y), bỏ freopen
#include <bits/stdc++.h>
using namespace std;

string a[1005]; // sửa: N ≤ 1000
int n;
void nhap(){
    cin >> n;
    string s;
    getline(cin,s); // nhay con tro xuong dong thu 2
    for(int i=0;i<n;i++) getline(cin,a[i]);
}
void xau_lon_nhat(){
    int max=0;
    for(int i=1;i<n;i++)
        if(a[i]>a[max]) max=i;
    cout << a[max] << endl;
}

void xau_dai_nhat(){
    int max=0;
    for(int i=1;i<n;i++)
        if(a[i].length()>a[max].length()) max=i;
    cout << a[max] << endl;
}

int main(){
    nhap();
    xau_lon_nhat();
    xau_dai_nhat();
}
