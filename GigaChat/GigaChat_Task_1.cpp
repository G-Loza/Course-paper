#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>
#include <limits>
#include <string>

// Константа для размерности матрицы
constexpr int MATRIX_SIZE = 5;

// Вспомогательный тип для наглядности
using Matrix = std::vector<std::vector<int>>;

// Очистка буфера ввода при ошибке (например, если ввели букву вместо числа)
void clearInputBuffer() {
    std::cin.clear(); // сбрасываем флаги ошибок
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очищаем буфер до конца строки
}

// Безопасный ввод одного целого числа
int readInteger(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            return value;
        }
        else {
            std::cout << "Ошибка ввода. Пожалуйста, введите целое число.\n";
            clearInputBuffer();
        }
    }
}

// Проверка на простоту (для натуральных чисел > 1)
bool isPrime(int n) {
    if (n <= 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;

    int limit = static_cast<int>(std::sqrt(n));
    for (int i = 3; i <= limit; i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}

// Сумма цифр числа по модулю
int sumOfDigits(int n) {
    n = std::abs(n);
    int sum = 0;
    if (n == 0) return 0;
    while (n > 0) {
        sum += n % 10;
        n /= 10;
    }
    return sum;
}

// Проверка "совершенности" (число равно сумме своих цифр)
bool isPerfect(int n) {
    return n == sumOfDigits(n);
}

// Генерация матрицы знаков: 1, 0 или -1
Matrix generateSignMatrix(const Matrix& source) {
    Matrix result(MATRIX_SIZE, std::vector<int>(MATRIX_SIZE));
    for (int i = 0; i < MATRIX_SIZE; ++i) {
        for (int j = 0; j < MATRIX_SIZE; ++j) {
            if (source[i][j] > 0) result[i][j] = 1;
            else if (source[i][j] < 0) result[i][j] = -1;
            else result[i][j] = 0;
        }
    }
    return result;
}

// Генерация матрицы простоты: 1 - простое, 0 - нет
Matrix generatePrimeMatrix(const Matrix& source) {
    Matrix result(MATRIX_SIZE, std::vector<int>(MATRIX_SIZE));
    for (int i = 0; i < MATRIX_SIZE; ++i) {
        for (int j = 0; j < MATRIX_SIZE; ++j) {
            result[i][j] = isPrime(source[i][j]) ? 1 : 0;
        }
    }
    return result;
}

// Генерация матрицы "совершенности": 1 - совершенно, 0 - нет
Matrix generatePerfectMatrix(const Matrix& source) {
    Matrix result(MATRIX_SIZE, std::vector<int>(MATRIX_SIZE));
    for (int i = 0; i < MATRIX_SIZE; ++i) {
        for (int j = 0; j < MATRIX_SIZE; ++j) {
            result[i][j] = isPerfect(source[i][j]) ? 1 : 0;
        }
    }
    return result;
}

// Ввод матрицы с клавиатуры
Matrix inputMatrix() {
    Matrix matrix(MATRIX_SIZE, std::vector<int>(MATRIX_SIZE));
    std::cout << "Введите элементы матрицы " << MATRIX_SIZE << "x" << MATRIX_SIZE << ":\n";
    std::cout << "(Вводите числа построчно, разделяя пробелом или Enter)\n\n";

    for (int i = 0; i < MATRIX_SIZE; ++i) {
        for (int j = 0; j < MATRIX_SIZE; ++j) {
            // Формируем понятную подсказку вида "A[1][1]: "
            matrix[i][j] = readInteger("A[" + std::to_string(i + 1) + "][" + std::to_string(j + 1) + "]: ");
        }
    }
    return matrix;
}

// Вывод матрицы в консоль
void printMatrix(const std::string& title, const Matrix& matrix) {
    std::cout << "\n" << title << ":\n";
    std::cout << std::string(title.length(), '=') << "\n";
    for (const auto& row : matrix) {
        for (int val : row) {
            std::cout << std::setw(6) << val << " ";
        }
        std::cout << "\n";
    }
}

int main() {
    setlocale(LC_ALL, "Russian"); // Для корректного отображения кириллицы в консоли Windows

    Matrix source = inputMatrix();

    Matrix signMatrix = generateSignMatrix(source);
    Matrix primeMatrix = generatePrimeMatrix(source);
    Matrix perfectMatrix = generatePerfectMatrix(source);

    printMatrix("Исходная матрица", source);
    printMatrix("Матрица знаков (-1, 0, 1)", signMatrix);
    printMatrix("Матрица простоты (1 - простое, 0 - нет)", primeMatrix);
    printMatrix("Матрица совершенности (1 - равно сумме цифр, 0 - нет)", perfectMatrix);

    return 0;
}
