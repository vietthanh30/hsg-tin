// Shim cho macOS (clang không có sẵn <bits/stdc++.h>).
// Trên Windows/MinGW, Code::Blocks, Dev-C++ (máy thi) thì header này đã có sẵn.
#pragma once
#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <cctype>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <functional>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <limits>
#include <list>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <set>
#include <sstream>
#include <stack>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
#include <chrono>
#include <fstream>

// GCC (MinGW) có sẵn std::__gcd; clang/libc++ thì không -> bổ sung để code mẫu trong tài liệu chạy được trên macOS.
#if defined(_LIBCPP_VERSION)
namespace std {
template <class T> inline T __gcd(T a, T b) { while (b) { T t = a % b; a = b; b = t; } return a; }
}
#endif
