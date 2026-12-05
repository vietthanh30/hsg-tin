# Đề thi Tin học trẻ bảng B – vòng chung kết, TP Hà Nội, năm học 2021 – 2022

## Tổng quan đề thi

| Bài | Tên bài | File chương trình | File input | File output | Điểm |
|---|---|---|---|---|---|
| 1 | Cặp số chẵn | EVENPAIR.* | EVENPAIR.INP | EVENPAIR.OUT |  |
| 2 | Phần thưởng | BONUS2.* | BONUS2.INP | BONUS2.OUT |  |
| 3 | Vị trí quan trọng | IMPPOS.* | IMPPOS.INP | IMPPOS.OUT |  |

*Dấu \* được thay thế bởi PAS, CPP hoặc PY tương ứng với ngôn ngữ lập trình sử dụng.*

> Đề và code trích từ *Tuyển tập đề thi Tin 9* (chuyentin.pro). Code của sách giữ nguyên, chỗ sai đã sửa và có dòng ghi chú `sửa:`. Tự làm trước, hết giờ mới mở phần lời giải.

---

## Bài 1. EVENPAIR – Cặp số chẵn

![Đề EVENPAIR](../phan-3-phan-dang-de/de-goc/EVENPAIR.png)

<details><summary>💡 Lời giải bài 1 (bấm để xem — tự làm trước!)</summary>

**Phân dạng:** bài [1.7](../phan-3-phan-dang-de/dang-01-co-ban.md) trong Phần 3

Đếm cặp 1 ≤ A ≤ B ≤ N (N ≤ 10^9) có A·B chẵn.
**Hướng giải:** phần bù: N(N+1)/2 − o(o+1)/2, o = ⌈N/2⌉ số lẻ.

**Code C++** ([EVENPAIR.cpp](../phan-3-phan-dang-de/loi-giai/EVENPAIR/EVENPAIR.cpp)):

```cpp
// EVENPAIR - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 156: Code C++ mẫu
#include<bits/stdc++.h>
using namespace std;
#define ll long long

void fre() {
    if(fopen("DOWRY.inp", "r")) {
    //    freopen("DOWRY.inp", "r", stdin);
      //  freopen("DOWRY.out", "w", stdout);
    }
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
}

ll n,a,b,x,y;

int main() {   // sửa: bản gốc thiếu kiểu int (g++ báo lỗi)
    fre();
    cin>>n;
    ll x = n/2;
    ll y = n - x;
    ll u = (x*(x-1))/2 + x;
    ll v = x*y;
    cout<<(u + v);//<<x<<" "<<y;


}
```

**Code Python** ([EVENPAIR.py](../phan-3-phan-dang-de/loi-giai/EVENPAIR/EVENPAIR.py)):

```python
n = int(input())

x = n // 2      # số chẵn
y = n - x       # số lẻ

u = x * (x - 1) // 2 + x    # a, b cùng chẵn
v = x * y                   # một số chẵn, một số lẻ

print(u + v)
```

Bộ test: [`../phan-3-phan-dang-de/loi-giai/EVENPAIR/tests/`](../phan-3-phan-dang-de/loi-giai/EVENPAIR/tests/) — chấm bài tự làm: `make cham BAI=EVENPAIR`.

</details>

---

## Bài 2. BONUS2 – Phần thưởng

![Đề BONUS2](../phan-3-phan-dang-de/de-goc/BONUS2.png)

<details><summary>💡 Lời giải bài 2 (bấm để xem — tự làm trước!)</summary>

**Phân dạng:** bài [4.10](../phan-3-phan-dang-de/dang-04-dem-cong-don.md) trong Phần 3

Bàn cờ N×N (N ≤ 10^9), K ≤ 10^6 ô thưởng. Đặt quân Mã ở ô không thưởng để tổng thưởng bị khống chế lớn nhất.
**Hướng giải:** đảo chiều: mỗi ô thưởng cộng giá trị vào 8 ô Mã có thể đứng; gom theo ô bằng sort (8·10^6 phần tử), loại ô có thưởng, lấy max.

**Code C++** ([BONUS2.cpp](../phan-3-phan-dang-de/loi-giai/BONUS2/BONUS2.cpp)):

```cpp
// BONUS2 - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 159: Code C++ mẫu
#include <bits/stdc++.h>
using namespace std;
#define ll long long

ll a[1100000],b[1100000];
unordered_map<ll,ll>f;

int main() {
  //  freopen("b.inp","r",stdin);
  //  freopen("b.out","w",stdout);
     ios_base::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
      int n,k;
      cin >> n >> k;
      for (int i = 1; i <= k; i++) {
          ll x;
          cin >> a[i] >> b[i] >> x;
          f[(a[i]-1) * n + b[i]] = x;
      }
      int moveX[] = {-2,-1,-2,-1,2,1,2,1};
      int moveY[] = {-1,-2,1,2,1,2,-1,-2};
      ll ans = 0;
      for (int i = 1; i <= k; i++) {
          for (int j = 0; j < 8; j++) {
              ll x = a[i] + moveX[j];
              ll y = b[i] + moveY[j];
              if (x > 0 && x <= n && y > 0 && y <= n && f[(x-1) * n + y] == 0) {
                  ll s = 0;
                  for (int z = 0; z < 8; z++)  {
                      ll x1 = x + moveX[z];
                      ll y1 = y + moveY[z];
                      if (x1 > 0 && x1 <= n && y1 > 0 && y1 <= n)
                          s += f[(x + moveX[z]-1) * n + y + moveY[z]];

                  }
                  if(s>ans){
                      ans=s;
                  }
              }
          }
      }
      cout << ans << endl;
      return 0;
}
```

Bộ test: [`../phan-3-phan-dang-de/loi-giai/BONUS2/tests/`](../phan-3-phan-dang-de/loi-giai/BONUS2/tests/) — chấm bài tự làm: `make cham BAI=BONUS2`.

</details>

---

## Bài 3. IMPPOS – Vị trí quan trọng

![Đề IMPPOS](../phan-3-phan-dang-de/de-goc/IMPPOS.png)

<details><summary>💡 Lời giải bài 3 (bấm để xem — tự làm trước!)</summary>

**Phân dạng:** bài [6.4](../phan-3-phan-dang-de/dang-06-quy-hoach-dong.md) trong Phần 3

Bảng 10^9×10^9, k ≤ 10^5 ô quà, đi phải/xuống. Đếm ô quà mà bỏ đi thì số quà tối đa giảm.
**Hướng giải:** LIS f[i] (kết thúc tại i), g[i] (bắt đầu tại i). Ô trên chuỗi tối ưu ⇔ f + g − 1 = L; quan trọng ⇔ là ô **duy nhất** có giá trị f đó trong các ô trên chuỗi tối ưu. Subtask m, n ≤ 100: QHĐ bảng, thử bỏ từng ô.

**Code C++** ([IMPPOS.cpp](../phan-3-phan-dang-de/loi-giai/IMPPOS/IMPPOS.cpp)):

```cpp
// IMPPOS - code trong "Tuyển tập đề thi Tin 9" (chuyentin.pro), trang 161: Code C++
#include<bits/stdc++.h>
using namespace std;
struct ct{
    long long x,y;
};
const int N=5e5+9;
ct q[N];
long long f[N],g[N],n,m,k,b[N],ans[N];
bool ss(ct a,ct b){
    if(a.x<b.x)return true;
    if(a.x>b.x)return false;
    if(a.y<b.y)return true;
    else return false;
}
int tim(long long x,int l,int r){
    int kq=0,mid;
    while(l<=r){
        mid=(l+r)/2;
        if(q[b[mid]].y<=x){
            kq=mid;
            l=mid+1;
        }
        else r=mid-1;
    }
    return b[kq];
}
int tim2(long long x,int l,int r){
    int kq=0,mid;
    while(l<=r){
        mid=(l+r)/2;
        if(q[b[mid]].y>=x){
            kq=mid;
            l=mid+1;
        }
        else r=mid-1;
    }
    return b[kq];
}
void giai(){
    cin>>n>>m>>k;
    for(int i=1;i<=k;i++)cin>>q[i].x>>q[i].y;
    ++k;
    q[k].x=q[k].y=1;
    ++k;
    q[k].x=n;
    q[k].y=m;
    sort(q+1,q+1+k,ss);
    //for(int i=1;i<=k;i++)cout<<q[i].x<<" "<<q[i].y<<endl;
    int r=1,t;
    b[1]=f[1]=1;
    //cout<<k<<endl;
    for(int i=2;i<=k;i++){
        //cout<<1<<endl;
        t=tim(q[i].y,1,f[r]);
        //cout<<q[i].y<<" "<<t<<" ";

        f[i]=f[t]+1;
        if(f[i]<=f[r]){
            if(q[b[f[i]]].y>=q[i].y)b[f[i]]=i;
        }
        else{
            b[f[i]]=i;
            r=i;
        }
        //cout<<f[i]<<endl;
    }
    //cout<<f[r]<<endl;
    memset(b,0,sizeof b);
    int r2=k;
    b[1]=k;
    g[k]=1;
    for(int i=k-1;i>=1;i--){
        t=tim2(q[i].y,1,g[r2]);
        g[i]=g[t]+1;
        //cout<<t<<" ";
        if(g[i]+f[i]-1==f[r])ans[f[i]]++;
        if(g[i]<=g[r2]){
            if(q[b[g[i]]].y<=q[i].y)b[g[i]]=i;
        }
        else{
            b[g[i]]=i;
            r2=i;
        }
        //cout<<g[i]<<" "<<f[i]<<endl;
    }
    int res=0;
    for(int i=2;i<=f[r];i++){
        if(ans[i]==1)res++;
    }
    cout<<res;
}
int main(){
    //freopen("vtqt.inp","r",stdin);
    //freopen("vtqt.out","w",stdout);
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    giai();
}
```

Bộ test: [`../phan-3-phan-dang-de/loi-giai/IMPPOS/tests/`](../phan-3-phan-dang-de/loi-giai/IMPPOS/tests/) — chấm bài tự làm: `make cham BAI=IMPPOS`.

</details>

— HẾT —
