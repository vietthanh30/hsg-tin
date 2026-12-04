#!/usr/bin/env bash
# Trích mọi khối ```cpp có hàm main() trong các file .md và biên dịch thử,
# và mọi khối ```python để kiểm tra cú pháp (py_compile),
# đảm bảo code mẫu trong tài liệu luôn biên dịch được.
set -u
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BUILD="$ROOT/.build/md"
rm -rf "$BUILD"; mkdir -p "$BUILD"
CXX="${CXX:-g++}"
total=0; bad=0; p2=0; p2bad=0
while IFS= read -r md; do
  awk -v out="$BUILD" -v base="$(echo "$md" | sed "s|$ROOT/||; s|/|__|g")" '
    /^```cpp/ {inb=1; k++; f=out "/" base "_" k ".cpp"; printf "" > f; next}
    /^```/ && inb {inb=0; close(f); next}
    inb {print >> f}
  ' "$md"
  awk -v out="$BUILD" -v base="$(echo "$md" | sed "s|$ROOT/||; s|/|__|g")" '
    /^```python/ {inb=1; k++; f=out "/" base "_" k ".py"; printf "" > f; next}
    /^```/ && inb {inb=0; close(f); next}
    inb {print >> f}
  ' "$md"
done < <(find "$ROOT/phan-1-kien-thuc" "$ROOT/phan-2-thuat-toan" "$ROOT/phan-3-phan-dang-de" "$ROOT/phan-4-de-thi" -name '*.md')
for f in "$BUILD"/*.cpp; do
  [[ -f "$f" ]] || continue
  grep -q "main(" "$f" || continue
  # Phần 2 là bản chép nguyên văn Cẩm nang (giữ cả lỗi gốc) -> chỉ thống kê, không tính là lỗi
  if [[ "$(basename "$f")" == phan-2-thuat-toan__* ]]; then
    p2=$((p2+1))
    $CXX -std=c++17 -fsyntax-only -w -I"$ROOT/scripts/include" "$f" 2>/dev/null || p2bad=$((p2bad+1))
    continue
  fi
  total=$((total+1))
  if ! $CXX -std=c++17 -fsyntax-only -Wall -I"$ROOT/scripts/include" "$f" 2>"$f.err"; then
    bad=$((bad+1)); echo "[CE] $(basename "$f")"; head -20 "$f.err"
  fi
done
py=0; pybad=0
PY="${PYTHON:-python3}"
for f in "$BUILD"/*.py; do
  [[ -f "$f" ]] || continue
  py=$((py+1))
  if ! "$PY" -m py_compile "$f" 2>"$f.err"; then
    pybad=$((pybad+1)); echo "[PY] $(basename "$f")"; tail -5 "$f.err"
  fi
done
echo "Phần 1 + 3: đã kiểm tra $total khối code C++, lỗi: $bad"
echo "Phần 2 (chép nguyên văn cẩm nang): $p2 khối code có main(), $p2bad khối không biên dịch được do lỗi của bản gốc (đã ghi chú trong tài liệu)"
echo "Python: đã kiểm tra cú pháp $py khối code, lỗi: $pybad"
[[ $bad -eq 0 && $pybad -eq 0 ]]
