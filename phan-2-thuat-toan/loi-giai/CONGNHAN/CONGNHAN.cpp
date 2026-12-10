// CONGNHAN - code trong "Cẩm nang thuật toán" (Phần 2, 02-xu-ly-so-lon), bỏ freopen
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef vector <int> vi;

void xuat(vi a){
    for(int i=0;i<a.size();i++) cout<<a[i];
}

// Xóa các số 0 vô nghĩa ở đầu.
void del_zero(vi &a) {
    reverse(a.begin(), a.end());

    while (a.size() >= 2)
        if (a.back() == 0) a.pop_back();
        else break;
    reverse(a.begin(), a.end());
}

// Viết thêm các số 0 ở đầu một số nguyên lớn a.
void add_zero(vi &a, int sz){
    // Đảo ngược vector lại để tối ưu thời gian khi thêm số 0 vào.
    reverse(a.begin(),a.end());

    while (a.size() < sz)
        a.push_back(0);

    reverse(a.begin(), a.end());
}

// Cân bằng độ dài hai số a và b bằng cách thêm các số 0 vào đầu.
void change(vi &a, vi &b){
    int sz = max(a.size(), b.size());
    add_zero(a, sz);
    add_zero(b, sz);
}

vi operator + (vi a, vi b) {
    change(a, b);
    int sz = a.size();
    vi c;
    int rem = 0;
    for (int i = sz - 1; i >= 0; --i) {
        int x = a[i] + b[i] + rem;
        rem = x / 10;
        x %= 10;
        c.push_back(x);
    }
    c.push_back(rem);
    reverse(c.begin(), c.end());
    del_zero(c);
    return c;
}

vi string_to_vi(string s){
    vi res;
    for(int i=0;i<s.size();i++){
        res.push_back(int(s[i])-48);
    }
    return res;
}

vi int_to_vi(int n){
    vi res;
    if (n == 0){
        res.push_back(n);
        return res;
    }
    while (n){
        res.push_back(n % 10);
        n /= 10;
    }
    reverse(res.begin(), res.end());
    return res;
}

// Nhân hai số lớn.
vi operator * (vi a, vi b)
{
    // Đảo ngược hai số trước để tiện tính toán.
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());

    // Resize trước mảng kết quả. Kết quả của tích có thể đạt tới số chữ
    // số bằng tổng độ dài của hai số ban đầu cộng lại và cộng thêm 1.
    vi c(a.size() + b.size() + 1);
    for (int i = 0; i < (int) a.size(); ++i)
        for (int j = 0; j < (int) b.size(); ++j){
            c[i + j] += (a[i] * b[j]);
            c[i + j + 1] += (c[i + j] / 10);
            c[i + j] %= 10;
        }

    // Xử lý nốt phần giá trị nhớ chưa được cộng hết.
    // Mảng c hiện tại đang là mảng kết quả bị đảo ngược.
    c.push_back(0);
    for (int i = 0; i < (int) c.size() - 1; ++i){
     c[i + 1] += (c[i] / 10);
     c[i] %= 10;
    }

    // Đảo ngược mảng c và xóa các chữ số 0 vô nghĩa ở đầu, ta sẽ thu được
    // tích a * b.
    reverse(c.begin(), c.end());
    del_zero(c);
    return c;
}

int m,n;


int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
string m, n;
    cin>>m>>n;
    vi mm = string_to_vi(m);
    vi nn = string_to_vi(n);
    vi aa = mm + nn;
    vi bb = mm * nn;
    xuat(aa);
    cout<<endl;
    xuat(bb);
}
