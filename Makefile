# make test            -> chấm tất cả lời giải
# make test BAI=TEN    -> chấm một bài
# make bai BAI=TEN   -> tạo exe/TEN/TEN.cpp từ khung exe/_mau.cpp
# make cham BAI=TEN  -> chấm bài tự làm exe/TEN/TEN.cpp
# make docs            -> kiểm tra code mẫu C++ (biên dịch) và Python (cú pháp) trong tài liệu .md
# make themis          -> xuất test Phần 3 sang cấu trúc Themis (.build/themis/ và .build/themis.zip)
.PHONY: test docs clean bai cham themis
test:
	@./scripts/test.sh $(BAI)
docs:
	@./scripts/check_md_code.sh
clean:
	rm -rf .build
bai:
	@test -n "$(BAI)" || { echo "Cách dùng: make bai BAI=TENBAI"; exit 2; }
	@test ! -e exe/$(BAI)/$(BAI).cpp || { echo "exe/$(BAI)/$(BAI).cpp đã có, không ghi đè"; exit 1; }
	@mkdir -p exe/$(BAI)/tests && sed 's/TENBAI/$(BAI)/g' exe/_mau.cpp > exe/$(BAI)/$(BAI).cpp && echo "Đã tạo exe/$(BAI)/$(BAI).cpp"
cham:
	@./scripts/cham.sh $(BAI)
themis:
	@python3 scripts/xuat_themis.py $(BAI)
