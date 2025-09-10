#include <ap_int.h>
#include <cstdio>
#include <cstdlib>

void compute_c(ap_int<16> a, ap_int<16> b, ap_int<16> &c);

static int check(ap_int<16> a, ap_int<16> b, ap_int<16> expect_c) {
    ap_int<16> c;
    compute_c(a, b, c);
    bool ok = (c == expect_c);
    std::printf("a=%d b=%d -> c=%d %s\n", (int)a, (int)b, (int)c, ok ? "PASS" : "FAIL");
    return ok ? 0 : 1;
}

int main() {
    int fails = 0;
    fails += check(0, 0, 0);
    fails += check(5, 3, 4);
    fails += check(-5, 3, 4);
    fails += check(5, -3, 4);
    fails += check(-5, -3, 4);

    fails += check(32767, 0, 32767);
    fails += check(0, 32767, 0);
    fails += check(123, 456, 0);
    fails += check(400, 300, 264);
    fails += check(30000, 29999, 244);

    std::printf("\nRESULT: %s\n", fails ? "FAIL" : "PASS");
    return fails ? EXIT_FAILURE : EXIT_SUCCESS;
}
