#include <iostream>
#include <iomanip>

const int N = 5;

// Совершенное число — число, равное сумме своих собственных делителей (6, 28, 496, ...)
bool isPerfect(long long n) {
    if (n <= 1) return false;           // 0, 1 и отрицательные — не совершенные
    long long sum = 1;                  // 1 всегда делитель
    for (long long i = 2; i * i <= n; ++i) {
        if (n % i == 0) {
            sum += i;
            if (i != n / i) sum += n / i;
        }
    }
    return sum == n;
}

// Простое число — > 1 и делится только на 1 и на себя
bool isPrime(long long n) {
    if (n < 2) return false;            // отрицательные, 0, 1 — не простые
    if (n < 4) return true;             // 2, 3
    if (n % 2 == 0) return false;       // отсекаем чётные > 2
    for (long long i = 3; i * i <= n; i += 2)
        if (n % i == 0) return false;
    return true;
}

// Знак числа: +1 — положительное, -1 — отрицательное, 0 — ноль
int getSign(long long n) {
    if (n > 0) return 1;
    if (n < 0) return -1;
    return 0;
}

void printMatrix(const int m[N][N]) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j)
            std::cout << std::setw(4) << m[i][j];
        std::cout << '\n';
    }
}

int main() {
    long long a[N][N];
    int perfectM[N][N], primeM[N][N], signM[N][N];

    std::cout << "Enter 25 numbers of the 5x5 matrix:\n";
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            std::cin >> a[i][j];

    // Заполняем три результирующие матрицы
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j) {
            perfectM[i][j] = isPerfect(a[i][j]) ? 1 : 0;
            primeM[i][j] = isPrime(a[i][j]) ? 1 : 0;
            signM[i][j] = getSign(a[i][j]);
        }

    std::cout << "\n=== Original matrix ===\n";
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j)
            std::cout << std::setw(8) << a[i][j];
        std::cout << '\n';
    }

    std::cout << "\n=== Perfect numbers (1 = perfect) ===\n";
    printMatrix(perfectM);

    std::cout << "\n=== Prime numbers (1 = prime) ===\n";
    printMatrix(primeM);

    std::cout << "\n=== Signs (+1 = pos, -1 = neg, 0 = zero) ===\n";
    printMatrix(signM);

    return 0;
}
