#!/usr/bin/env bash
# Chấm bài tự làm trong exe/<TEN>/<TEN>.cpp
#   ./scripts/cham.sh CATHINH
# Test lấy từ exe/<TEN>/tests/, phan-3-phan-dang-de/loi-giai/<TEN>/tests/ và phan-4-de-thi/loi-giai/<TEN>/tests/ (nếu có).
set -u
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
name="${1:-}"
[[ -n "$name" ]] || { echo "Cách dùng: make cham BAI=TENBAI"; exit 2; }
src="$ROOT/exe/$name/$name.cpp"
[[ -f "$src" ]] || { echo "Không thấy $src (tạo bằng: make bai BAI=$name)"; exit 2; }
BUILD="$ROOT/.build/exe"; mkdir -p "$BUILD"
CXX="${CXX:-g++}"
if ! $CXX -std=c++17 -O2 -Wall -I"$ROOT/scripts/include" "$src" -o "$BUILD/$name"; then
  echo "[CE ] $name: lỗi biên dịch"; exit 1
fi
pass=0; fail=0
for dir in "$ROOT/exe/$name/tests" "$ROOT/phan-3-phan-dang-de/loi-giai/$name/tests" "$ROOT/phan-4-de-thi/loi-giai/$name/tests"; do
  for inp in "$dir"/*.inp; do
    [[ -f "$inp" ]] || continue
    exp="${inp%.inp}.out"; [[ -f "$exp" ]] || continue
    label="${inp#$ROOT/}"
    # chạy trong .build/exe để chương trình không thấy file .INP -> đọc stdin
    if ! got="$(cd "$BUILD" && timeout 5 "./$name" < "$inp" 2>/dev/null)"; then
      echo "[RE/TLE] $label"; fail=$((fail+1)); continue
    fi
    if [[ "$(echo "$got" | sed 's/[[:space:]]*$//')" == "$(sed 's/[[:space:]]*$//' "$exp")" ]]; then
      echo "[OK ] $label"; pass=$((pass+1))
    else
      echo "[WA ] $label"
      echo "  mong đợi:  $(head -c 200 "$exp" | tr '\n' ' ')"
      echo "  nhận được: $(echo "$got" | head -c 200 | tr '\n' ' ')"
      fail=$((fail+1))
    fi
  done
done
if [[ $((pass+fail)) -eq 0 ]]; then
  echo "Biên dịch OK. Chưa có test – thêm vào exe/$name/tests/ (01.inp, 01.out, ...)"; exit 0
fi
echo "-----"; echo "$name: đúng $pass / $((pass+fail)) test"
[[ $fail -eq 0 ]]
