# Chương 4. Mảng đếm – map – set – nén tọa độ

*(Cẩm nang: SONN2, CHUCAI. Bộ đề: CHUDE 2020, TANGQUA 2018, TAMBIA 2018, VOTE 2021, BONUS2 2022, ROBOT4 2024)*

## 4.1. Mảng đếm số nguyên

Giá trị nhỏ (≤ 10^6 – 10^7) → dùng mảng `cnt[v]`. Giá trị âm → **dịch chỉ số** `cnt[v + OFFSET]`.

Ví dụ SONN2: tìm số nguyên dương nhỏ nhất **không** xuất hiện trong dãy.

```cpp
#include <bits/stdc++.h>
using namespace std;
const int MX = 1000001;
bool seen[MX + 1];
int main() {
    int n; cin >> n;
    for (int i = 0; i < n; i++) { long long x; cin >> x; if (x >= 1 && x <= MX) seen[x] = true; }
    int ans = 1;
    while (seen[ans]) ans++;     // đáp án <= n+1
    cout << ans << "\n";
}
```

## 4.2. Mảng đếm ký tự (CHUCAI)

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    string s; getline(cin, s);
    int cnt[26] = {};
    for (char c : s) if (isalpha(c)) cnt[tolower(c) - 'a']++;
    for (int i = 0; i < 26; i++) if (cnt[i]) cout << char('a' + i) << " " << cnt[i] << "\n";
}
```

## 4.3. map – khi giá trị lớn hoặc khóa phức tạp

`map<long long,int>`: khóa tới 10^18, khóa là `pair`, `string`… Mỗi thao tác O(log n).
`unordered_map`: nhanh hơn (O(1) trung bình) nhưng không sắp thứ tự.

**Kỹ thuật "đảo chiều" (BONUS2 – THT 2022):** bàn cờ 10^9 × 10^9, không thể thử mọi ô đặt Mã. Thay vào đó, từ mỗi ô thưởng "phát" giá trị tới 8 ô có thể khống chế nó, cộng dồn theo ô bằng map/sort → [lời giải](../phan-3-phan-dang-de/loi-giai/BONUS2/BONUS2.cpp).

## 4.4. Đếm cặp bằng map: số cặp (i < j) có a_i + a_j = S

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<long long> a = {1, 5, 3, 3, 7, -1};
    long long S = 6, pairs = 0;
    map<long long, long long> cnt;
    for (auto x : a) {
        pairs += cnt[S - x];     // đếm các phần tử trước x ghép được với x
        cnt[x]++;
    }
    cout << pairs << "\n";       // (1,5) (3,3) (7,-1) -> 3
}
```

## 4.5. Nén tọa độ (rời rạc hóa)

Khi chỉ quan tâm **thứ tự** các giá trị (≤ 10^5 giá trị nhưng lớn tới 10^9): thay mỗi giá trị bằng thứ hạng của nó, rồi dùng mảng.

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<long long> a = {1000000000, 5, 77, 5, -3};
    vector<long long> v = a;
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    for (auto &x : a) x = lower_bound(v.begin(), v.end(), x) - v.begin();   // 3 1 2 1 0
    for (auto x : a) cout << x << " ";
    cout << "\n";
}
```

## 4.6. Gom nhóm theo khóa (ROBOT4 – HSG 2024)

Nhóm các ô theo `A mod K` bằng `unordered_map<long long, vector<int>>`, xử lý từng nhóm, lưu đáp án theo khóa, trả lời truy vấn bằng tra cứu → [lời giải](../phan-3-phan-dang-de/loi-giai/ROBOT4/ROBOT4.cpp).

---

## Bài tập
| Bài | Gợi ý |
|---|---|
| CHUDE (HSG 2020) | đếm số giá trị khác nhau, a ≤ 10^6 → mảng `bool` |
| TANGQUA (HSG 2018) | đánh dấu `has[x + 10^5]`, đếm x > 0 có cả x và −x |
| TAMBIA (HSG 2018) | đếm tần suất, sort giảm, cộng k giá trị đầu |
| VOTE (HSG 2021) | đếm 'X' từng cột; N = 5000 → 25 triệu ký tự, đọc nhanh |
| BONUS2 (THT 2022) | map/sort theo ô, bỏ ô có thưởng |
| MM1 (HSG 2023) | `set` các số tách được trong xâu |
