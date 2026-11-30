# Chương 13. Stack – Queue – Deque

*(Cẩm nang: STACK, DCTRAI, QUEUE860, MINIMUM)*

## 13.1. Stack – kiểm tra dãy ngoặc

```cpp
#include <bits/stdc++.h>
using namespace std;
bool valid(const string &s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') st.push(c);
        else {
            if (st.empty()) return false;
            char o = st.top(); st.pop();
            if ((c == ')' && o != '(') || (c == ']' && o != '[') || (c == '}' && o != '{')) return false;
        }
    }
    return st.empty();
}
int main() { cout << valid("{[()()]}") << valid("([)]") << "\n"; }   // 10
```

## 13.2. Ngăn xếp đơn điệu – phần tử gần nhất bên trái lớn hơn/nhỏ hơn (DCTRAI)

Với mỗi i, tìm j < i gần nhất có a_j < a_i ⇒ đoạn [j+1, i] là **đoạn trái dài nhất** mà mọi phần tử ≥ a_i. O(n).

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<int> a = {3, 1, 4, 1, 5, 9, 2, 6};
    int n = a.size();
    vector<int> L(n);
    stack<int> st;                                   // chứa chỉ số, giá trị tăng dần
    for (int i = 0; i < n; i++) {
        while (!st.empty() && a[st.top()] >= a[i]) st.pop();
        L[i] = st.empty() ? -1 : st.top();            // gần nhất bên trái có a < a[i]
        st.push(i);
        cout << i - L[i] << " ";                      // độ dài đoạn trái dài nhất >= a[i]
    }
    cout << "\n";
}
```

Ứng dụng: **hình chữ nhật lớn nhất trong biểu đồ cột**, đoạn con có min là a_i…

## 13.3. Queue – hàng đợi (QUEUE860)

Vào trước ra trước; dùng cho **BFS** (Chương 14) và mô phỏng xếp hàng.

## 13.4. Deque – min/max trên cửa sổ trượt (MINIMUM)

Với mỗi đoạn độ dài k, in min. Giữ trong deque các chỉ số có giá trị **tăng dần**; phần tử đầu là min. O(n).

```cpp
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<int> a = {1, 3, -1, -3, 5, 3, 6, 7};
    int k = 3;
    deque<int> dq;
    for (int i = 0; i < (int)a.size(); i++) {
        while (!dq.empty() && a[dq.back()] >= a[i]) dq.pop_back();
        dq.push_back(i);
        if (dq.front() <= i - k) dq.pop_front();       // ra khỏi cửa sổ
        if (i >= k - 1) cout << a[dq.front()] << " ";  // -1 -3 -3 -3 3 3
    }
    cout << "\n";
}
```

> Ví dụ trong bộ đề: **HVCON (2019)** còn có lời giải O(mn) bằng deque 2 lần (min theo hàng rồi theo cột) thay cho chặt nhị phân.

---

## Bài tập
1. **STACK** – cài đặt các lệnh push/pop/top.
2. **DCTRAI** – đoạn trái dài nhất ≥ a_i của mỗi phần tử.
3. **MINIMUM** – min mọi cửa sổ độ dài k, n ≤ 10^6.
4. HVCON (2019) bằng deque 2 chiều.
