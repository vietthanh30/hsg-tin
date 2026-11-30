# make test            -> chấm tất cả lời giải
# make test BAI=TEN    -> chấm một bài
# make docs            -> kiểm tra code mẫu trong tài liệu .md biên dịch được
.PHONY: test docs clean
test:
	@./scripts/test.sh $(BAI)
docs:
	@./scripts/check_md_code.sh
clean:
	rm -rf .build
