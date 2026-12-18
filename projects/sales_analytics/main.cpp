#include "sales_ledger.hpp"
#include <charconv>
#include <iostream>
#include <string_view>

int main(int argc, char** argv) {
    try {
        std::vector<long long> values{120, 80, 200, 150, 90};
        if (argc > 1) {
            values.clear();
            for (int i = 1; i < argc; ++i) {
                const std::string_view argument(argv[i]);
                long long amount = 0;
                const auto parsed = std::from_chars(argument.data(), argument.data() + argument.size(), amount);
                if (parsed.ec != std::errc{} || parsed.ptr != argument.data() + argument.size())
                    throw std::invalid_argument("usage: sales_analytics [nonnegative daily totals...]");
                values.push_back(amount);
            }
        }
        sample::sales::SalesLedger ledger(values);
        std::cout << "Days: " << ledger.size() << "\nTotal: " << ledger.total(0, ledger.size())
                  << "\nPeak: " << ledger.peak(0, ledger.size()) << '\n';
        if (argc == 1) {
            ledger.correct(1, 100);
            std::cout << "After day 1 correction: " << ledger.total(0, ledger.size())
                      << "\nWindow [1,4) total: " << ledger.total(1, 4) << '\n';
        }
    } catch (const std::exception& error) { std::cerr << "Error: " << error.what() << '\n'; return 1; }
}
