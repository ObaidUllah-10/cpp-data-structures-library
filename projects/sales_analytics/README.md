# Sales analytics ledger

[All projects](../README.md) · [Logic](sales_ledger.hpp) · [CLI](main.cpp) · [Expected demo output](../../tests/expected/project_sales_analytics.txt)

Maintain daily nonnegative totals, correct a day, and query sums and peak daily values over arbitrary windows. A Fenwick tree handles sums; a segment tree handles maxima.

## Run

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -I include projects/sales_analytics/main.cpp -o sales_analytics
./sales_analytics
./sales_analytics 10 20 30
```

Run from the repository root; use `.\sales_analytics.exe` in PowerShell. CMake target: `project_sales_analytics`.

Default output:

```text
Days: 5
Total: 640
Peak: 200
After day 1 correction: 660
Window [1,4) total: 450
```

Custom command-line values are parsed as complete nonnegative integers and summarized without applying the demonstration correction. Malformed/negative values or an unrepresentable total produce an error and exit code 1. Values are integer units, not floating-point currency; choose a consistent unit such as cents for a real application.

## Model

`SalesLedger(values)` fixes the number of days. `correct(day,amount)` replaces one day's value; `total(begin,end)` and `peak(begin,end)` use zero-based half-open ranges. Empty valid ranges return zero. Invalid indices/ranges throw.

The raw values let replacement compute a delta for the Fenwick tree. The same replacement updates the segment-tree leaf. Both updates take O(log n), and both query types take O(log n). Construction takes O(n), with O(n) storage.

Before mutation, the ledger rejects negative values and checks that the new whole-ledger sum fits in `long long`. Since all amounts are nonnegative, every partial sum is bounded by that total. This adds application-level overflow guarantees beyond the generic Fenwick/segment structures. Failed validation leaves the ledger unchanged.

## Extend it

Add CSV import, product-specific ledgers, or weekly/monthly reports. If negative refunds are introduced, re-evaluate the zero identity for maxima and the proof that all intermediate sums fit: checking only the grand total is no longer sufficient.
