#include "testlib.h"
int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    for (int i = 0; i < 3; i++) { inf.readLong(-1000000000000000000LL, 1000000000000000000LL, "x"); inf.readSpace(); }
    inf.readLong(1LL, 1000000000000000000LL, "M"); inf.readEoln();
    inf.readEof();
}
