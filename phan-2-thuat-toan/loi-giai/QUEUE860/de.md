# QUEUE860 – Cài đặt Queue

*Phần 2 – chương XII. Stack – Queue – Deque ([12-stack-queue-deque.md](../../cpp/12-stack-queue-deque.md), bài 61)*

![hàng đợi](../../hinh/queue-hangdoi.png)

Trước các quầy bán vé thường có một hàng đợi (cấu tạo bởi hai hàng rào song song) để đảm bảo khách hàng phải xếp hàng một để mua vé. Tên mỗi khách hàng được kí hiệu bởi một số nguyên dương (có thể trùng tên). Bạn có hai loại thao tác:
- **0 x**: gọi khách hàng tên **x** đứng vào hàng đợi.
- **1**: bán vé cho khách hàng đang đứng sát quầy vé và mời khách ra khỏi hàng đợi.

Bạn được yêu cầu thực hiện **k** thao tác, sau mỗi thao tác hãy cho biết những khách hàng nào đang ở trong hàng đợi.

**Input**
- Dòng đầu là số tự nhiên **k**
- **k** dòng tiếp theo, mỗi dòng ghi **1** trong **2** thao tác:
  - **0 x**
  - **1**

**Output**
- Ứng với mỗi thao tác **0**, xuất ra danh sách các khách hàng tính từ sát quầy vé về cuối hàng đợi.
- Ứng với mỗi thao tác **1**, ta xuất số đầu là tên khách hàng vừa mua vé và rời khỏi hàng đợi, sau đó đến danh sách các khách hàng còn lại tính từ sát quầy vé về cuối hàng đợi.
- Nếu khi gọi thao tác **1** mà trong hàng đợi không còn khách hàng ta xuất **-1**, các thao tác sau không cần làm.

**Ví dụ**

| Input | Output | Giải thích |
|---|---|---|
| 10<br>0 3<br>0 5<br>1<br>0 3<br>0 2<br>1<br>1<br>1<br>1<br>0 2 | 3<br>3 5<br>**3** 5<br>5 3<br>5 3 2<br>**5** 3 2<br>**3** 2<br>**2**<br>-1 | số gạch chân là tên khách hàng mua được vé, đến thao tác thứ 9, trong hàng đợi không còn khách. |
