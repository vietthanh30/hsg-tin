# HSG Judge – hệ thống chấm bài trực tuyến

Tài liệu thiết kế và triển khai hệ thống chấm bài trực tuyến (online judge) cho học sinh ôn thi HSG Tin 9. Có hai hướng, viết thành hai bộ tài liệu riêng:

| Thư mục | Hướng | Mã nguồn |
|---|---|---|
| [dmoj-setup/](dmoj-setup/README.md) | Cài **DMOJ gốc**, tự Việt hoá. Phần chung cho cả hai hướng nằm ở đây: kiến trúc, phần cứng, máy chấm, định dạng test, kỳ thi, vận hành | [DMOJ/online-judge](https://github.com/DMOJ/online-judge) |
| [vnoj/](vnoj/README.md) | **Clone VNOJ** (bản DMOJ đã Việt hoá của VNOI) vào repo riêng `hsg-judge-online`, tuỳ biến giao diện và tính năng trên đó | [VNOI-Admin/OJ](https://github.com/VNOI-Admin/OJ) |

Dữ liệu chấm dùng chung cho cả hai: [`dmoj-test/`](../dmoj-test/README.md) (94 bài, sinh bằng `make dmoj`).
