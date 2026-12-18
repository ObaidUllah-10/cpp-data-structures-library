#include "pipeline.hpp"
#include <charconv>
#include <iostream>
#include <string_view>

int main(int argc, char** argv) {
    try {
        std::vector<int> input{2, 3, 4, 5, 6};
        if (argc > 1) {
            input.clear();
            for (int i = 1; i < argc; ++i) {
                const std::string_view argument(argv[i]);
                int value = 0;
                const auto parsed = std::from_chars(argument.data(), argument.data() + argument.size(), value);
                if (parsed.ec != std::errc{} || parsed.ptr != argument.data() + argument.size())
                    throw std::invalid_argument("usage: task_pipeline [integers in -10000..10000]");
                input.push_back(value);
            }
        }
        const auto output = sample::pipeline::squares(input);
        std::cout << "Processed: " << output.size() << "\nSquares:";
        for (auto value : output) std::cout << ' ' << value;
        std::cout << '\n';
    } catch (const std::exception& error) { std::cerr << "Error: " << error.what() << '\n'; return 1; }
}
