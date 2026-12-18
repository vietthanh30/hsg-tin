# II. CÁC THUẬT TOÁN XỬ LÝ SỐ LỚN

> Bản gốc: [thuat_toan_NQV.pdf – trang 6](../thuat_toan_NQV.pdf#page=9)

## 1. So sánh 2 số lớn

> **Công dụng**: giúp so sánh 2 số nguyên lớn đến 10⁶ chữ số.

### Bài 6. SO – So sánh

Cho 2 số nguyên dương **A, B (0 < A, B ≤ 10¹⁰⁰).**

**Yêu cầu:** hãy so sánh giá trị của 2 số.

**Dữ liệu** gồm 2 dòng:
- Dòng đầu chứa số **A.**
- Dòng thứ 2 chứa số **B.**

**Kết quả** gồm 1 dòng duy nhất, chứa số **-1, 0** hoặc **1** lần lượt tương ứng với các trường hợp sau: **A < B, A = B, và A > B.**

**Ví dụ:**

| Input | Output |
|---|---|
| 12345678900000001<br>12345678900000000 | 1 |

**Giải**

Với các số a, b quá lớn (đến 1000 chữ số) thì không có kiểu dữ liệu số nào lưu trữ được. Ta có thể dùng kiểu string để lưu các giá trị này dưới dạng 1 xâu kí tự.

Viết hàm so sánh để mô phỏng việc so sánh giá trị của 2 số lớn này.

Chú ý:
- 98 < 123 nếu là kiểu số
- Nhưng '98' > '123' nếu là 2 xâu kí tự.

thêm chữ số '0' vào xâu ngắn hơn để 2 xâu có độ dài bằng nhau

**code c++**

```cpp
#include <bits/stdc++.h>
using namespace std;

string a, b;

int main() {
    cin>>a>>b;
    while(a.size()<b.size()) a='0'+a;
    while(a.size()>b.size()) b='0'+b;
    if(a > b) cout<<"1";
    if(a < b) cout<<"-1";
    if(a == b) cout<<"0";
}
```

## 2. Cộng 2 số tự nhiên lớn (string)

### Bài 7. CONGSLN – Cộng số nguyên lớn

Cho 2 số tự nhiên **A, B**. Tính **A + B.**

**Input:** gồm 2 số tự nhiên **A, B (A, B ≤ 10¹⁰⁰⁰)**

**Output**: ghi tổng của **A, B.**

**Giới hạn:**
- **50%** test có **A, B ≤ 10¹⁶**
- **50%** test có **A, B ≤ 10¹⁰⁰⁰**

**Ví dụ:**

| Input | Output |
|---|---|
| 56<br>987 | 1043 |

**Giải, sub1**

Khai báo các biến kiểu long long, thực hiện phép cộng bình thường

**Giải, sub2**

Khai báo các biến kiểu string, viết hàm cộng để mô phỏng lại phép cộng.

Thực hiện cộng từng cặp chữ số từ phải qua trái theo hàng dọc.

**Code c++, sub2**

```cpp
#include <bits/stdc++.h>
using namespace std;


string a, b, c;

string cong(string a, string b){
    while(a.size()<b.size()) a = '0'+a;
    while(b.size()<a.size()) b = '0'+b;
    int nho = 0;
    int t = 0;
    string c = "";
    for(int i=a.size()-1;i>=0;i--){
        t = (int(a[i])-48) + (int(b[i])-48) + nho;
        nho = t/10;
        if(t>9) t = t % 10;
        c = char(t+48) + c;
    }
    if(nho>0) c = "1"+c;
    return c;
}

int main(){
    cin>>a>>b;
    c = cong(a, b);
    cout<<c;
}
```

## 3. Phép nhân 1 số lớn (string) với số nguyên (long long)

### Bài 8. NHAN – Phép nhân

Cho 2 số nguyên dương **a, b (a ≤ 10¹⁰⁰⁰, b ≤ 10⁹)**. Tính **a * b**.

**Input**: gồm 2 số nguyên dương **a, b (a, b ≤ 10¹⁰⁰⁰).**

**Output**: ghi kết quả so sánh

**Ví dụ:**

| Input | Output |
|---|---|
| 1234<br>50 | 61700 |

**Giới hạn**:
- 75 % test có a ≤ 10⁹.
- 25% test không có ràng buộc gì thêm.

**giải, sub1**

Khai báo các biến a, b kiểu long long.

Thực hiện phép nhân 2 số bình thường.

**Giải, sub2**

Viết hàm nhân 1 số lớn (string) với 1 số nguyên, trả về kết quả là 1 số nguyên lớn (string).

Mô phỏng phép nhân hàng dọc. Lấy từng chữ số của số a từ phải qua trái, nhân với số b, lấy chữ số cuối vào kết quả, ghi nhớ phần còn lại sang cột tiếp theo

```
   123
*   45
-------
  5535
```

3 * 45 = 135, viết 5 nhớ 13

2 * 45 = 90, cộng 13 bằng 103, viết 3 nhớ 10

1 * 45 = 45, cộng 10 là 55

đáp án 5535

**code c++**

```cpp
#include <bits/stdc++.h>
using namespace std;

string a;
long long b;

string mul(string a,long long b){
    string s="";
    long long  carry=0,x;

    for(int j=a.size()-1;j>=0;j--){
        x = (int(a[j])-48) * b + carry;
            carry = x / 10;
            s = char(x%10+48)+s;
    }
    while(carry){
         s=char(carry % 10 + 48)+s;
            carry /= 10;
    }
    return s;
}


int main() {
    cin>>a>>b;
    cout<<mul(a,b);
}
```

## 4. Cộng, nhân 2 số nguyên lớn

### Bài 9. CONGNHAN – Cộng nhân số nguyên lớn

Cho 2 số nguyên dương **a, b** có tối đa **1000** chữ số. Hãy tính tổng và tích của 2 số này.

**Input**: 2 số **a, b**

**Output:** tổng và tích.

**Ví dụ:**

| Input | Output |
|---|---|
| 123<br>45 | 168<br>5535 |

**giải**

sử dụng vector để lưu từng chữ số của số cần tính toán

```
vector a[]   1   2   3
             0   1   2

vector b[]   0   4   5
             0   1   2

vector c[]   1   6   8
             0   1   2
```

cộng

```
            9   2   3     nhớ = 1
            0   9   8
        --------------
c[]  1  2   0   1
c[]  1  2   0   1   0
```

phép nhân

```
            6   7   8   9
                9   8   7
-------------------------
            8   8   8   3
        7   8   9   6
    5   3   9   9
-------------------------
          c[3]
```

**code c++**

```cpp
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
```
