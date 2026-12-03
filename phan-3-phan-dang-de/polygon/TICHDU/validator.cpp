#include "testlib.h"
int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int a = inf.readInt(1, 10000, "a"); inf.readSpace();
    int b = inf.readInt(1, 10000, "b"); inf.readSpace();
    inf.readInt(2, 1000000000, "c"); inf.readEoln();
    ensuref(a < b, "can a < b");
    inf.readEof();
}
