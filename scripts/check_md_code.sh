#!/usr/bin/env bash
# Trích mọi khối ```cpp có hàm main() trong các file .md và biên dịch thử,
# đảm bảo code mẫu trong tài liệu luôn biên dịch được.
set -u
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BUILD="$ROOT/.build/md"
rm -rf "$BUILD"; mkdir -p "$BUILD"
CXX="${CXX:-g++}"
total=0; bad=0
while IFS= read -r md; do
  awk -v out="$BUILD" -v base="$(echo "$md" | sed "s|$ROOT/||; s|/|__|g")" '
    /^```cpp/ {inb=1; k++; f=out "/" base "_" k ".cpp"; printf "" > f; next}
    /^```/ && inb {inb=0; close(f); next}
    inb {print >> f}
  ' "$md"
done < <(find "$ROOT/phan-1-kien-thuc" "$ROOT/phan-2-thuat-toan" "$ROOT/phan-3-phan-dang-de" -name '*.md')
for f in "$BUILD"/*.cpp; do
  [[ -f "$f" ]] || continue
  grep -q "main(" "$f" || continue
  total=$((total+1))
  if ! $CXX -std=c++17 -fsyntax-only -Wall -I"$ROOT/scripts/include" "$f" 2>"$f.err"; then
    bad=$((bad+1)); echo "[CE] $(basename "$f")"; head -20 "$f.err"
  fi
done
echo "Đã kiểm tra $total khối code, lỗi: $bad"
[[ $bad -eq 0 ]]
