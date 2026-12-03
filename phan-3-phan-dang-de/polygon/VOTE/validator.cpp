#include "testlib.h"
int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    int n = inf.readInt(1, 5000, "N"); inf.readEoln();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) { inf.readToken("[!-~]{1,10}", "o"); if (j + 1 < n) inf.readSpace(); }
        inf.readEoln();
    }
    inf.readEof();
}
