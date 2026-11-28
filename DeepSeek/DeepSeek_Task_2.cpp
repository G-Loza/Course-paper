#include <iostream>
#include <vector>

class NQueensSolver {
public:
    explicit NQueensSolver(int n)
        : n_(n),
        count_(0),
        used_col_(n, false),
        used_diag1_(2 * n - 1, false),   // главные диагонали: r + c
        used_diag2_(2 * n - 1, false)    // побочные диагонали: r - c + n - 1
    {
    }

    // Запуск поиска всех расстановок. Возвращает их количество.
    long long Solve() {
        count_ = 0;
        Backtrack(0);
        return count_;
    }

private:
    void Backtrack(int row) {
        // Базовый случай: все N ферзей успешно расставлены
        if (row == n_) {
            ++count_;
            return;
        }

        for (int col = 0; col < n_; ++col) {
            const int d1 = row + col;              // индекс главной диагонали
            const int d2 = row - col + n_ - 1;     // индекс побочной диагонали

            // Проверяем, что столбец и обе диагонали свободны
            if (used_col_[col] || used_diag1_[d1] || used_diag2_[d2]) {
                continue;
            }

            // Ставим ферзя — помечаем клетки как занятые
            used_col_[col] = true;
            used_diag1_[d1] = true;
            used_diag2_[d2] = true;

            Backtrack(row + 1);   // рекурсивно расставляем ферзей ниже

            // Снимаем пометки (backtracking)
            used_col_[col] = false;
            used_diag1_[d1] = false;
            used_diag2_[d2] = false;
        }
    }

    int n_;
    long long count_;
    std::vector<bool> used_col_;
    std::vector<bool> used_diag1_;
    std::vector<bool> used_diag2_;
};

int main() {
    int n = 0;
    std::cout << "Введите N: ";
    if (!(std::cin >> n) || n <= 0) {
        std::cerr << "Ошибка: N должно быть положительным целым числом.\n";
        return 1;
    }

    // N > 27 практически нереально перебрать полным backtracking'ом
    if (n > 27) {
        std::cerr << "N слишком велико для полного перебора.\n";
        return 1;
    }

    NQueensSolver solver(n);
    const long long total = solver.Solve();

    if (total == 0) {
        std::cout << "Для N = " << n << " решений не существует.\n";
    }
    else {
        std::cout << "Количество расстановок для N = " << n
            << ": " << total << '\n';
    }

    return 0;
}
