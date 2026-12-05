# Đề thi Tin học trẻ bảng B – vòng sơ khảo, TP Hà Nội, năm học 2023 – 2024

**Thời gian làm bài: 150 phút**

## Tổng quan đề thi

| Bài | Tên bài | File chương trình | File input | File output | Điểm |
|---|---|---|---|---|---|
| 1 | MaxA | MAXA.* | MAXA.INP | MAXA.OUT | 100 |
| 2 | Tổng chéo | TONGCHEO1.* | TONGCHEO1.INP | TONGCHEO1.OUT | 100 |
| 3 | Đoạn con 3 | DOANCON3.* | DOANCON3.INP | DOANCON3.OUT | 100 |
| 4 | Num9 | NUM9.* | NUM9.INP | NUM9.OUT | 100 |

*Dấu \* được thay thế bởi PAS, CPP hoặc PY tương ứng với ngôn ngữ lập trình sử dụng.*

> Đề và code trích từ *Tuyển tập đề thi Tin 9* (chuyentin.pro). Code của sách giữ nguyên, chỗ sai đã sửa và có dòng ghi chú `sửa:`. Tự làm trước, hết giờ mới mở phần lời giải.

---

## Bài 1. MAXA – MaxA

![Đề MAXA](../phan-3-phan-dang-de/de-goc/MAXA.png)

<details><summary>💡 Lời giải bài 1 (bấm để xem — tự làm trước!)</summary>

**Phân dạng:** bài [1.15](../phan-3-phan-dang-de/dang-01-co-ban.md) trong Phần 3

Điền +, −, × vào A ? A để được số lớn nhất.
**Hướng giải:** lấy max của A + A, A − A, A · A. |A| tới 10^9 nên A · A tới 10^18: phải dùng `long long`.

**Code C++** ([MAXA.cpp](../phan-3-phan-dang-de/loi-giai/MAXA/MAXA.cpp)):

```cpp
// MAXA - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 111: Code:
#include <bits/stdc++.h>
using namespace std;
#define ll long long

ll a,b,c,d,e;

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin >> a;
    ll c = a + a;    // sửa: bản gốc khai báo int c, d, e nên a * a tràn số khi |A| > 46340
    ll d = a - a;
    ll e = a * a;
    cout <<max({c,d,e});
}
```

Bộ test: [`../phan-3-phan-dang-de/loi-giai/MAXA/tests/`](../phan-3-phan-dang-de/loi-giai/MAXA/tests/) — chấm bài tự làm: `make cham BAI=MAXA`.

</details>

---

## Bài 2. TONGCHEO1 – Tổng chéo

![Đề TONGCHEO1](../phan-3-phan-dang-de/de-goc/TONGCHEO1.png)

<details><summary>💡 Lời giải bài 2 (bấm để xem — tự làm trước!)</summary>

**Phân dạng:** bài [1.16](../phan-3-phan-dang-de/dang-01-co-ban.md) trong Phần 3

Bảng N×N (N ≤ 10^9) điền 1..N², Q truy vấn tổng hai đường chéo qua ô (x, y), lấy dư 10^9+7.
**Hướng giải:** mỗi đường chéo là một cấp số cộng (công sai n+1 hoặc n−1): tìm số hạng đầu, số số hạng theo (x, y), dùng công thức tổng cấp số cộng; trừ ô (x, y) bị tính hai lần. Cẩn thận lấy dư và số âm.

**Code C++** ([TONGCHEO1.cpp](../phan-3-phan-dang-de/loi-giai/TONGCHEO1/TONGCHEO1.cpp)):

```cpp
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
```

Bộ test: [`../phan-3-phan-dang-de/loi-giai/TONGCHEO1/tests/`](../phan-3-phan-dang-de/loi-giai/TONGCHEO1/tests/) — chấm bài tự làm: `make cham BAI=TONGCHEO1`.

</details>

---

## Bài 3. DOANCON3 – Đoạn con 3

![Đề DOANCON3](../phan-3-phan-dang-de/de-goc/DOANCON3.png)

<details><summary>💡 Lời giải bài 3 (bấm để xem — tự làm trước!)</summary>

**Phân dạng:** bài [6.6](../phan-3-phan-dang-de/dang-06-quy-hoach-dong.md) trong Phần 3

Ba đoạn con liên tiếp không giao nhau có tổng lớn nhất.
**Hướng giải:** dp[i][k] = tổng lớn nhất khi xét i phần tử và chọn k đoạn; last[i][k] = tốt nhất khi đoạn thứ k kết thúc tại i (nối tiếp đoạn cũ hoặc mở đoạn mới). O(3n).

**Code C++** ([DOANCON3.cpp](../phan-3-phan-dang-de/loi-giai/DOANCON3/DOANCON3.cpp)):

```cpp
// DOANCON3 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 116: code sub3
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll maxN = 1e5 + 5;
const ll INF = 1e18;

ll n, a[maxN], dp[maxN][5], last[maxN][5];
                // max val khi chon j doan
                // khi chon j doan co last max
ll Solve(){
    for (ll i = 0; i <= n; ++i){
        dp[i][0] = 0;
        dp[i][1] = dp[i][2] = dp[i][3] = -INF;
        last[i][1] = last[i][2] = last[i][3] = -INF;
    }
    for (ll k = 1; k <= 3; ++k)
        for (ll i = 1; i <= n; ++i){
            if (i == 1)
                last[i][k] = dp[i - 1][k - 1] + a[i];
            else
                last[i][k] = max(last[i - 1][k] + a[i], // noi tiep
                                 dp[i - 1][k - 1] + a[i]); // doan moi
            dp[i][k] = max(dp[i - 1][k], last[i][k]);
        }
    return dp[n][3];
}

void input(){
    cin >> n;
    for (ll i = 1; i <= n; ++i)
        cin >> a[i];
    cout << Solve();
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    input();
    return 0;
}
```

Các bản subtask (C++): [DOANCON3_sub1.cpp](../phan-3-phan-dang-de/loi-giai/DOANCON3/DOANCON3_sub1.cpp).

Bộ test: [`../phan-3-phan-dang-de/loi-giai/DOANCON3/tests/`](../phan-3-phan-dang-de/loi-giai/DOANCON3/tests/) — chấm bài tự làm: `make cham BAI=DOANCON3`.

</details>

---

## Bài 4. NUM9 – Num9

![Đề NUM9](../phan-3-phan-dang-de/de-goc/NUM9.png)

<details><summary>💡 Lời giải bài 4 (bấm để xem — tự làm trước!)</summary>

**Phân dạng:** bài [5.12](../phan-3-phan-dang-de/dang-05-sap-xep-tham-lam-nhi-phan.md) trong Phần 3

Chọn 9 phần tử chia thành 3 bộ ba, tổng ba tích lớn nhất.
**Hướng giải:** sắp xếp; mỗi bộ ba lấy số âm nhỏ nhất hoặc số dương lớn nhất theo 4 kiểu (âm·âm·âm, âm·âm·dương, …), thử các cách phối hợp rồi hoán vị 9 số đã chọn.

**Code C++** ([NUM9.cpp](../phan-3-phan-dang-de/loi-giai/NUM9/NUM9.cpp)):

```cpp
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
```

Bộ test: [`../phan-3-phan-dang-de/loi-giai/NUM9/tests/`](../phan-3-phan-dang-de/loi-giai/NUM9/tests/) — chấm bài tự làm: `make cham BAI=NUM9`.

</details>

— HẾT —
