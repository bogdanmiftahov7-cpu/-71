#include "variant_mine.hpp"
#include "variant_tests.hpp"

#include <iostream>
#include <iterator>
#include <string>

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string(argv[1]) == "--test") {
        const auto tests = Individual::run_variant_tests();
        std::size_t passed = 0;
        for (const auto& [name, ok] : tests) {
            std::cout << (ok ? "OK   " : "FAIL ") << name << '\n';
            if (ok) ++passed;
        }
        std::cout << "Пройдено " << passed << " из " << tests.size() << '\n';
        return passed == tests.size() ? 0 : 1;
    }

    const std::string text((std::istreambuf_iterator<char>(std::cin)),
                           std::istreambuf_iterator<char>());
    const auto input = TaskVariant::parse(text);
    const auto error = TaskVariant::validate(input);
    if (!error.empty()) {
        std::cerr << "Ошибка: " << error << '\n';
        return 1;
    }

    std::cout << TaskVariant::to_json(TaskVariant::calculate(input)) << '\n';
}
