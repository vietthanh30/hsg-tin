#!/usr/bin/env bash
# Biên dịch và chấm tất cả lời giải trong phan-2-thuat-toan/loi-giai, phan-3-phan-dang-de/loi-giai và
# phan-4-de-thi/loi-giai (hoặc 1 bài). Bài có checker.py (nhiều đáp án đúng) thì chấm bằng checker.
#   ./scripts/test.sh            -> chấm tất cả
#   ./scripts/test.sh CATHINH    -> chấm 1 bài
# Mỗi bài: loi-giai/<TEN>/<TEN>.cpp và loi-giai/<TEN>/tests/*.inp + *.out
set -u
# dung <dir> <inp> <file output>: 0 nếu output đúng (so khớp bỏ khoảng trắng cuối dòng, hoặc qua checker.py)
dung() {
  if [[ -f "$1/checker.py" ]]; then
    python3 - "$1/checker.py" "$2" "${2%.inp}.out" "$3" <<'PY'
import importlib.util, sys
sp = importlib.util.spec_from_file_location('c', sys.argv[1]); c = importlib.util.module_from_spec(sp); sp.loader.exec_module(c)
r = lambda f: open(f, 'rb').read()
sys.exit(0 if c.check(r(sys.argv[4]), r(sys.argv[3]), judge_input=r(sys.argv[2])) else 1)
PY
  else
    [[ "$(sed 's/[[:space:]]*$//' "$3")" == "$(sed 's/[[:space:]]*$//' "${2%.inp}.out")" ]]
  fi
}
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SOLS=("$ROOT/phan-3-phan-dang-de/loi-giai" "$ROOT/phan-4-de-thi/loi-giai" "$ROOT/phan-2-thuat-toan/loi-giai")
BUILD="$ROOT/.build"
mkdir -p "$BUILD"
CXX="${CXX:-g++}"
FLAGS="-std=c++17 -O2 -Wall -I$ROOT/scripts/include"

pass=0; fail=0; failed=()
for dir in "${SOLS[0]}"/*/ "${SOLS[1]}"/*/ "${SOLS[2]}"/*/; do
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
    (cd "$BUILD" && timeout 10 "./$name" < "$inp" > "$BUILD/$name.got" 2>/dev/null)
    got="$(cat "$BUILD/$name.got")"
    if ! dung "$dir" "$inp" "$BUILD/$name.got"; then
      ok=0; echo "[WA ] $name  test $(basename "$inp")"
      echo "  mong đợi: $(head -c 200 "$exp" | tr '\n' ' ')"
      echo "  nhận được: $(echo "$got" | head -c 200 | tr '\n' ' ')"
    fi
  done
  if [[ $ok -eq 1 ]]; then echo "[OK ] $name ($n test)"; pass=$((pass+1)); else fail=$((fail+1)); failed+=("$name"); fi
done
# Lời giải Python (nếu có): loi-giai/<TEN>/<TEN>.py
for dir in "${SOLS[0]}"/*/ "${SOLS[1]}"/*/ "${SOLS[2]}"/*/; do
  name="$(basename "$dir")"
  [[ $# -gt 0 && "$name" != "$1" ]] && continue
  py="$dir/$name.py"
  [[ -f "$py" ]] || continue
  ok=1; n=0
  for inp in "$dir"/tests/*.inp; do
    [[ -f "$inp" ]] || continue
    n=$((n+1))
    (cd "$BUILD" && timeout 20 python3 "$py" < "$inp" > "$BUILD/$name.py.got" 2>/dev/null)
    if ! dung "$dir" "$inp" "$BUILD/$name.py.got"; then
      ok=0; echo "[WA ] $name.py  test $(basename "$inp")"
    fi
  done
  if [[ $ok -eq 1 ]]; then echo "[OK ] $name.py ($n test)"; pass=$((pass+1)); else fail=$((fail+1)); failed+=("$name.py"); fi
done
echo "-----"
echo "Đạt: $pass   Sai: $fail ${failed[*]:-}"
[[ $fail -eq 0 ]]
