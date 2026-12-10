# STACK – Cài đặt stack

*Phần 2 – chương XII. Stack – Queue – Deque ([12-stack-queue-deque.md](../../cpp/12-stack-queue-deque.md), bài 1)*

![cây đựng đĩa CD](../../hinh/stack-cd.png)

Cho các đĩa cd được đánh số (có thể trùng nhau) và 1 cây đựng đĩa. Bạn có 2 thao tác sau:
- **0 x**: lấy đĩa **x** bỏ vào cây
- **1**: lấy đĩa trên cùng ra khỏi cây đĩa

Bạn được yêu cầu thực hiện **n** thao tác, sau mỗi thao tác hãy cho biết những đĩa nào đang ở trong cây đựng đĩa.

**Input**
- Dòng đầu là số tự nhiên **n (0 < n < 100)**
- **n** dòng tiếp theo, mỗi dòng ghi 1 trong 2 thao tác:
  - **0 x**
  - **1**

**Output**
- Ứng với mỗi thao tác <u>**0 x**</u> ta xuất ra danh sách các đĩa trong cây từ dưới lên.
- Ứng với mỗi thao tác <u>**1**</u> ta xuất số đầu là đĩa được lấy ra, sau đó đến danh sách các đĩa còn lại trong cây từ dưới lên.
- Nếu khi gọi thao tác **1** mà trong cây không còn đĩa ta xuất **-1**, các thao tác sau không cần làm.

Ví dụ:

| Input | Output | Giải thích |
|---|---|---|
| 10<br>0 3<br>0 5<br>1<br>0 3<br>0 2<br>1<br>1<br>1<br>1<br>0 2 | 3<br>3 5<br><u>5</u> 3<br>3 3<br>3 3 2<br><u>2</u> 3 3<br><u>3</u> 3<br><u>3</u><br>-1 | đến thao tác thứ 9, trong cây không còn đĩa. |
