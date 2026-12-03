/* Module 2 core: budget status, percentages and the 50/30/20 split.
 * WebAssembly:  python3 -m ziglang cc -target wasm32-freestanding -O2 -nostdlib \
 *               -Wl,--no-entry -o budget_core.wasm budget_core.c               */
#define EXPORT(n) __attribute__((export_name(n)))

static double round_cash(double x) { return (double)(long long)(x * 100.0 + (x < 0.0 ? -0.5 : 0.5)) / 100.0; }

/* Percentage of the limit that has been spent. No limit but some spending counts as 100. */
EXPORT("bp_percent") double bp_percent(double limit, double spent) {
    if (limit > 0.0) return spent / limit * 100.0;
    return spent > 0.0 ? 100.0 : 0.0;
}

/* 0 = no limit set, 1 = on track, 2 = close (80% or more), 3 = limit reached, 4 = over the limit */
EXPORT("bp_status") int bp_status(double limit, double spent) {
    double p;
    if (limit <= 0.0 && spent <= 0.0) return 0;
    p = bp_percent(limit, spent);
    if (p >= 100.0) return spent > limit ? 4 : 3;
    if (p >= 80.0) return 2;
    return 1;
}

/* 50/30/20 starter split: idx 0 = needs, 1 = wants, 2 = savings. */
EXPORT("bp_split") double bp_split(double income, int idx) {
    static const int pct[3] = {50, 30, 20};
    if (income <= 0.0 || idx < 0 || idx > 2) return 0.0;
    return round_cash(income * pct[idx] / 100.0);
}

/* Income not yet given a limit (negative when limits exceed income). */
EXPORT("bp_unallocated") double bp_unallocated(double income, double total_limits) {
    return round_cash(income - total_limits);
}
