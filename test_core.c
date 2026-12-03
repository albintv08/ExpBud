#include <stdio.h>
#include "expense_core.c"
#include "budget_core.c"
static int fails = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)
int main(void) {
    et_clear();
    CHECK(et_add(120.5, 0, 2026*12+10) == 0);
    CHECK(et_add(79.5, 0, 2026*12+10) == 1);
    CHECK(et_add(40.0, 5, 2026*12+9) == 2);
    CHECK(et_add(-5.0, 1, 0) == -1);
    et_summary(-1, -1);  CHECK(et_result(0) == 240.0 && et_result(1) == 3.0 && et_result(2) == 0.0);
    et_summary(2026*12+10, -1); CHECK(et_result(0) == 200.0 && et_result(3) == 200.0);
    et_summary(-1, 5);   CHECK(et_result(0) == 40.0 && et_result(2) == 5.0);
    CHECK(bp_status(0, 0) == 0 && bp_status(100, 50) == 1 && bp_status(100, 80) == 2);
    CHECK(bp_status(100, 100) == 3 && bp_status(100, 130) == 4 && bp_status(0, 10) == 4);
    CHECK(bp_split(50000, 0) == 25000.0 && bp_split(50000, 1) == 15000.0 && bp_split(50000, 2) == 10000.0);
    CHECK(bp_unallocated(1000, 1200) == -200.0);
    printf(fails ? "%d test(s) failed\n" : "All C tests passed\n", fails);
    return fails != 0;
}
