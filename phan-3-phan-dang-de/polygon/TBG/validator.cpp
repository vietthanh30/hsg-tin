#include "testlib.h"
int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int x = inf.readInt(1, 100000, "X"); inf.readSpace();
    int y = inf.readInt(1, 100000, "Y"); inf.readSpace();
    inf.readInt(1, 100000, "Z"); inf.readEoln();
    ensuref(y < x, "Y phai nho hon X");
    inf.readEof();
}
