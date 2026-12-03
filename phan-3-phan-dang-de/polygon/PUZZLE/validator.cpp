#include "testlib.h"
int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    for (int i = 0; i < 3; i++) {
        inf.readLong(1LL, 2000000000LL, "a"); inf.readSpace();
        inf.readLong(1LL, 2000000000LL, "b"); inf.readEoln();
    }
    inf.readEof();
}
