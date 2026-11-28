#include <iostream>
#include <cstdint>

void solveNQueens(int row, int n, uint32_t columns, uint32_t diag1, uint32_t diag2, uint64_t& count) {
    if (row == n) {
        count++;
        return;
    }

    uint32_t available = ((1U << n) - 1) & ~(columns | diag1 | diag2);

    while (available) {
        // Исправленная строка: используем 1U вместо унарного минуса
        //uint32_t pos = available & (uint32_t)(-static_cast<int32_t>(available));
        // Но лучше и безопаснее использовать стандартный трюк с выделением младшего бита:
        // uint32_t pos = available & (~available + 1); 
        // Или самый чистый вариант:
        //uint32_t pos = available & (static_cast<uint32_t>(0 - available));

        // Самый идиоматичный и безопасный вариант (рекомендуется):
        // uint32_t pos = available & (uint32_t)(-(int32_t)available); 

        // Однако на практике в 99% случаев используют просто:
        //uint32_t pos = available & (-available); // <-- Эта строка вызывает warning, но часто работает

        // ПРАВИЛЬНЫЙ И НАИБОЛЕЕ РАСПРОСТРАНЕННЫЙ СПОСОБ:
        //uint32_t pos = available & (~available + 1);

        // ЕЩЕ ОДИН ЧИТАЕМЫЙ СПОСОБ (использует встроенные функции компилятора):
        // uint32_t pos = available & (available ^ (available - 1)); 

        // Для абсолютной чистоты кода лучше всего использовать литерал:
        uint32_t pos = available & (0U - available);

        solveNQueens(row + 1, n, columns | pos, (diag1 | pos) << 1, (diag2 | pos) >> 1, count);
        available &= available - 1;
    }
}

int main() {
    int n;
    std::cout << "Введите размер доски N: ";
    if (!(std::cin >> n) || n <= 0) {
        std::cerr << "Ошибка: введите положительное целое число." << std::endl;
        return 1;
    }
    if (n > 32) {
        std::cerr << "Ошибка: для N > 32 требуется 64-битная арифметика." << std::endl;
        return 1;
    }

    uint64_t solutionCount = 0;
    solveNQueens(0, n, 0, 0, 0, solutionCount);
    std::cout << "Количество решений для N = " << n << ": " << solutionCount << std::endl;
    return 0;
}
