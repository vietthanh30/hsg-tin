// Sinh test VOTE ngay trên Polygon. Polygon từ chối test trên ~16 MB nên test lớn nhất dùng N = 2800 (~15,7 MB);
// N = 5000 (~48 MB) không đưa lên được.
// gen N tiLeX seed  -> N phiếu, mỗi ô là "X" với xác suất tiLeX/100, còn lại "0"
#include "testlib.h"
int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int n = atoi(argv[1]), p = atoi(argv[2]);
    printf("%d\n", n);
    for (int i = 0; i < n; i++) {
        std::string line;
        line.reserve(2 * n);
        for (int j = 0; j < n; j++) {
            if (j) line += ' ';
            line += (rnd.next(100) < p) ? 'X' : '0';
        }
        printf("%s\n", line.c_str());
    }
}
