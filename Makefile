# make test            -> chấm tất cả lời giải (Phần 2, 3, 4)
# make test BAI=TEN    -> chấm một bài
# make docs            -> kiểm tra code mẫu C++ (biên dịch) và Python (cú pháp) trong tài liệu .md
# make dmoj            -> xuất test sang định dạng DMOJ (thư mục dmoj-test/)
# make themis          -> xuất test Phần 3 sang cấu trúc Themis (.build/themis/ và .build/themis.zip)
.PHONY: test docs clean dmoj themis
test:
	@./scripts/test.sh $(BAI)
docs:
	@./scripts/check_md_code.sh
clean:
	rm -rf .build
dmoj:
	@python3 scripts/xuat_dmoj.py $(BAI)
themis:
	@python3 scripts/xuat_themis.py $(BAI)
