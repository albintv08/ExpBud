/* Module 1 core: expense totals and category summary.
 * Native test:  gcc -O2 -o test_core test_core.c && ./test_core
 * WebAssembly:  python3 -m ziglang cc -target wasm32-freestanding -O2 -nostdlib \
 *               -Wl,--no-entry -o expense_core.wasm expense_core.c            */
#define EXPORT(n) __attribute__((export_name(n)))
#define MAX_ITEMS 8192
#define MAX_CATS 16

typedef struct { double amount; int cat; int ym; } Item;   /* ym = year*12 + month-1 */

static Item items[MAX_ITEMS];
static int item_count = 0;
static double result[MAX_CATS + 3];   /* [0]=total [1]=count [2]=top category [3..]=per category */

static double round_money(double x) { return (double)(long long)(x * 100.0 + (x < 0.0 ? -0.5 : 0.5)) / 100.0; }

EXPORT("et_clear") void et_clear(void) { item_count = 0; }

/* Adds one expense. Returns its index, or -1 if the input is invalid or the table is full. */
EXPORT("et_add") int et_add(double amount, int cat, int ym) {
    if (item_count >= MAX_ITEMS || amount <= 0.0 || cat < 0 || cat >= MAX_CATS) return -1;
    items[item_count].amount = amount;
    items[item_count].cat = cat;
    items[item_count].ym = ym;
    return item_count++;
}

/* Summarizes the stored items. ym < 0 means all months; cat < 0 means all categories. */
EXPORT("et_summary") void et_summary(int ym, int cat) {
    int i, k, top = -1;
    double best = 0.0;
    for (i = 0; i < MAX_CATS + 3; i++) result[i] = 0.0;
    for (i = 0; i < item_count; i++) {
        if ((ym < 0 || items[i].ym == ym) && (cat < 0 || items[i].cat == cat)) {
            result[0] += items[i].amount;
            result[1] += 1.0;
            result[3 + items[i].cat] += items[i].amount;
        }
    }
    for (k = 0; k < MAX_CATS; k++) {
        result[3 + k] = round_money(result[3 + k]);
        if (result[3 + k] > best) { best = result[3 + k]; top = k; }
    }
    result[0] = round_money(result[0]);
    result[2] = (double)top;
}

EXPORT("et_result") double et_result(int i) { return (i >= 0 && i < MAX_CATS + 3) ? result[i] : 0.0; }
