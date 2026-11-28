#include <iostream>
#include <string>
#include <cctype>

int main() {
    std::string line;
    std::getline(std::cin, line); // читаем строку целиком, включая пробелы

    std::string filtered;
    filtered.reserve(line.size());

    for (unsigned char ch : line) {
        if (std::isalnum(ch)) {
            filtered.push_back(static_cast<char>(std::tolower(ch)));
        }
    }

    bool isPalindrome = true;
    std::size_t left = 0;
    std::size_t right = filtered.size();

    while (left < right) {
        if (filtered[left] != filtered[right - 1]) {
            isPalindrome = false;
            break;
        }
        ++left;
        --right;
    }

    std::cout << (isPalindrome ? "да" : "нет") << '\n';
    return 0;
}
