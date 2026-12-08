#include <cassert>
#include <limits>
#include <sstream>
#include <vector>

// Проверяем исходные программы без копирования их реализации.
#define main task1Main
#include "task1_variant_v.cpp"
#undef main
#define main task2Main
#include "task2_library.cpp"
#undef main

void checkCounts(const std::vector<Book>& library,
                 std::size_t fiction, std::size_t technical) {
    std::ostringstream withSwitch;
    std::ostringstream withoutSwitch;
    std::ostringstream expected;
    expected << "Художественных книг: " << fiction << '\n'
             << "Технических книг: " << technical << '\n';
    auto* oldOut = std::cout.rdbuf(withSwitch.rdbuf());
    printCountsWithSwitch(library.data(), static_cast<int>(library.size()));
    std::cout.rdbuf(withoutSwitch.rdbuf());
    printCountsWithoutSwitch(library.data(), static_cast<int>(library.size()));
    std::cout.rdbuf(oldOut);
    assert(withSwitch.str() == expected.str());
    assert(withoutSwitch.str() == expected.str());
}

void checkInvalidBook(const std::string& author, const std::string& title,
                      int type) {
    bool rejected = false;
    try {
        Book book(author, title, type);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    assert(rejected);
}

void checkArray(const std::string& input, int expectedCode) {
    std::istringstream in(input);
    std::ostringstream out;
    std::ostringstream errors;
    auto* oldIn = std::cin.rdbuf(in.rdbuf());
    auto* oldOut = std::cout.rdbuf(out.rdbuf());
    auto* oldErrors = std::cerr.rdbuf(errors.rdbuf());
    std::cin.clear();
    const int code = task1Main();
    std::cin.rdbuf(oldIn);
    std::cout.rdbuf(oldOut);
    std::cerr.rdbuf(oldErrors);
    std::cin.clear();
    assert(code == expectedCode);
    if (code == 0) {
        for (int i = 0; i < 10; ++i) {
            const std::string row = "values[" + std::to_string(i) + "] = "
                                  + std::to_string(i - 5) + "; адрес: ";
            const std::string offset = "; смещение: " + std::to_string(i)
                + " элементов, " + std::to_string(i * sizeof(short)) + " байт";
            const auto start = out.str().find(row);
            assert(start != std::string::npos);
            const auto end = out.str().find('\n', start);
            assert(out.str().substr(start, end - start).find(offset) != std::string::npos);
        }
    } else {
        assert(!errors.str().empty());
    }
}

int main() {
    checkArray("-5 -4 -3 -2 -1 0 1 2 3 4", 0);
    checkArray("abc", 1);
    checkArray("1 2", 1);
    checkArray(std::to_string(static_cast<long long>(std::numeric_limits<short>::max()) + 1), 1);
    checkCounts({}, 0, 0);
    checkCounts({{"A", "B", 1}}, 1, 0);
    checkCounts({{"A", "B", 2}}, 0, 1);
    checkCounts({{"A", "B", 1},
                 {"C", "D", 2},
                 {"E", "F", 1}}, 2, 1);
    checkInvalidBook("", "Title", 1);
    checkInvalidBook("Author", "", 2);
    checkInvalidBook(" \t", "Title", 1);
    checkInvalidBook("Author", "\r\n", 2);
    checkInvalidBook("Author", "Title", 99);
    std::cout << "Все проверки пройдены.\n";
    return 0;
}
