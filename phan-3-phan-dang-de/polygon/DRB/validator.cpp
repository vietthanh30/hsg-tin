#include "testlib.h"
int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    long long s1 = inf.readLong(1LL, 1000000000LL, "S1"); inf.readEoln();
    inf.readLong(1LL, 1000000000LL, "V1"); inf.readEoln();
    long long s2 = inf.readLong(1LL, 1000000000LL, "S2"); inf.readEoln();
    inf.readLong(1LL, 1000000000LL, "V2"); inf.readEoln();
    ensuref(s1 != s2, "S1 phai khac S2");
    inf.readEof();
}
