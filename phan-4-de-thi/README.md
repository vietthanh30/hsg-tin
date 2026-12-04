# PHẦN 4 – ĐỀ THI THỬ

Các đề kiểm tra / thi thử trọn vẹn để luyện **đúng thể thức phòng thi**: làm trong thời gian quy định, đọc/ghi file `.INP`/`.OUT`, rồi tự chấm bằng bộ test.

| Đề | Thời gian | Bài | Dạng (đối chiếu [Phần 3](../phan-3-phan-dang-de/README.md)) |
|---|---|---|---|
| [Đề kiểm tra số 2](de-kiem-tra-02.md) ([PDF gốc](de-goc/de-kiem-tra-02.pdf)) | 150 phút | CDIV (6đ) · GIFT (6đ) · GAME (8đ) | số học – đếm theo ước · QHĐ dãy con tăng · QHĐ "ếch nhảy" |

## Cách luyện một đề

1. Mở file đề, bấm giờ 150 phút. **Không** mở mục "💡 Hướng giải".
2. Viết bài vào `exe/<MA_BAI>/<MA_BAI>.cpp` (`make bai BAI=CDIV` tạo khung sẵn).
3. Hết giờ, chấm: `make cham BAI=CDIV` (lấy test trong `phan-4-de-thi/loi-giai/CDIV/tests/`).
4. Đọc hướng giải và lời giải mẫu, ghi lại lỗi đã mắc.

Lời giải mẫu (C++ và Python) cùng bộ test nằm trong [`loi-giai/<MA_BAI>/`](loi-giai/); `make test BAI=CDIV` chấm lời giải mẫu.
Test gồm ví dụ trong đề, trường hợp biên, test ngẫu nhiên nhỏ (đáp án tính bằng vét cạn độc lập và đối chiếu với lời giải mẫu) và test lớn đúng giới hạn của đề (đáp án từ lời giải mẫu).
