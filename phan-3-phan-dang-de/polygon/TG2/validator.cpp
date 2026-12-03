#include "testlib.h"
int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int n = inf.readInt(1, 20, "N"); inf.readEoln();
    for (int i = 0; i < n; i++) { inf.readInt(1, 100, "T_i"); inf.readEoln(); }
    inf.readEof();
}
