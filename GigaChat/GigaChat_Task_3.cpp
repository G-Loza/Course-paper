#include <iostream>
#include <string>
#include <cctype>

// Функция для очистки строки: оставляет только буквы и цифры, 
// приводя их к нижнему регистру для регистронезависимого сравнения.
std::string preprocess(const std::string& input) {
    std::string result;
    result.reserve(input.size()); // Резервируем память для оптимизации
    for (char ch : input) {
        if (std::isalnum(static_cast<unsigned char>(ch))) {
            result.push_back(std::tolower(static_cast<unsigned char>(ch)));
        }
    }
    return result;
}

// Функция проверки на палиндром с использованием двух указателей.
// Возвращает true, если строка является палиндромом.
bool isPalindrome(const std::string& s) {
    size_t left = 0;
    size_t right = s.size();
    if (right == 0) return true; // Пустая строка считается палиндромом
    --right; // Переходим от размера к индексу последнего символа

    while (left < right) {
        if (s[left] != s[right]) {
            return false;
        }
        ++left;
        --right;
    }
    return true;
}

int main() {
    // std::getline считывает строку целиком, включая пробелы, до символа переноса строки.
    std::string input;
    std::getline(std::cin, input);

    // Предобработка входных данных
    std::string cleaned = preprocess(input);

    // Проверка и вывод результата строго в требуемом формате
    if (isPalindrome(cleaned)) {
        std::cout << "да" << std::endl;
    }
    else {
        std::cout << "нет" << std::endl;
    }

    return 0;
}
