#!/usr/bin/env bash
# Biên dịch và chấm tất cả lời giải trong phan-3-phan-dang-de/loi-giai và phan-4-de-thi/loi-giai (hoặc 1 bài).
#   ./scripts/test.sh            -> chấm tất cả
#   ./scripts/test.sh CATHINH    -> chấm 1 bài
# Mỗi bài: loi-giai/<TEN>/<TEN>.cpp và loi-giai/<TEN>/tests/*.inp + *.out
set -u
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SOLS=("$ROOT/phan-3-phan-dang-de/loi-giai" "$ROOT/phan-4-de-thi/loi-giai")
BUILD="$ROOT/.build"
mkdir -p "$BUILD"
CXX="${CXX:-g++}"
FLAGS="-std=c++17 -O2 -Wall -I$ROOT/scripts/include"

pass=0; fail=0; failed=()
for dir in "${SOLS[0]}"/*/ "${SOLS[1]}"/*/; do
  name="$(basename "$dir")"
  [[ $# -gt 0 && "$name" != "$1" ]] && continue
  src="$dir/$name.cpp"
  [[ -f "$src" ]] || continue
  if ! $CXX $FLAGS "$src" -o "$BUILD/$name" 2>"$BUILD/$name.err"; then
    echo "[CE ] $name"; cat "$BUILD/$name.err"; fail=$((fail+1)); failed+=("$name"); continue
  fi
  ok=1; n=0
  for inp in "$dir"/tests/*.inp; do
    [[ -f "$inp" ]] || continue
    n=$((n+1))
    exp="${inp%.inp}.out"
    # chạy trong thư mục tạm để chương trình không tìm thấy file .INP -> đọc stdin
    got="$(cd "$BUILD" && timeout 10 "./$name" < "$inp" 2>/dev/null)"
    if [[ "$(echo "$got" | sed 's/[[:space:]]*$//')" != "$(sed 's/[[:space:]]*$//' "$exp")" ]]; then
      ok=0; echo "[WA ] $name  test $(basename "$inp")"
      echo "  mong đợi: $(head -c 200 "$exp" | tr '\n' ' ')"
      echo "  nhận được: $(echo "$got" | head -c 200 | tr '\n' ' ')"
    fi
  done
  if [[ $ok -eq 1 ]]; then echo "[OK ] $name ($n test)"; pass=$((pass+1)); else fail=$((fail+1)); failed+=("$name"); fi
done
# Lời giải Python (nếu có): loi-giai/<TEN>/<TEN>.py
for dir in "${SOLS[0]}"/*/ "${SOLS[1]}"/*/; do
  name="$(basename "$dir")"
  [[ $# -gt 0 && "$name" != "$1" ]] && continue
  py="$dir/$name.py"
  [[ -f "$py" ]] || continue
  ok=1; n=0
  for inp in "$dir"/tests/*.inp; do
    [[ -f "$inp" ]] || continue
    n=$((n+1))
    got="$(cd "$BUILD" && timeout 20 python3 "$py" < "$inp" 2>/dev/null)"
    if [[ "$(echo "$got" | sed 's/[[:space:]]*$//')" != "$(sed 's/[[:space:]]*$//' "${inp%.inp}.out")" ]]; then
      ok=0; echo "[WA ] $name.py  test $(basename "$inp")"
    fi
  done
  if [[ $ok -eq 1 ]]; then echo "[OK ] $name.py ($n test)"; pass=$((pass+1)); else fail=$((fail+1)); failed+=("$name.py"); fi
done
echo "-----"
echo "Đạt: $pass   Sai: $fail ${failed[*]:-}"
[[ $fail -eq 0 ]]
