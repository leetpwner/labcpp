#include <cmath>
#include <cstdio>

int main() {
    const int MAX_TERMS = 100000;
    const int MAX_DIGITS = 18;
    long double x, eps;

    std::printf("Введите аргумент: ");
    int count = std::scanf("%Lf", &x);
    if (count == 1) {
        std::printf("Введите точность: ");
        count += std::scanf("%Lf", &eps);
    }

    if (count != 2 || !std::isfinite(x) ||
        !std::isfinite(eps) || eps <= 0) {
        std::printf("Некорректные данные\n");
    } else {
        // Вычисление суммы ряда
        long double sum = 0;
        long double term = x / 6;
        bool finished = false;
        for (int i = 1; i <= MAX_TERMS && !finished && std::isfinite(term); ++i) {
            sum += term;
            const long double next = -term * x * x / ((2 * i + 2LL) * (2 * i + 3LL));
            finished = std::abs(next) < eps && std::abs(next) <= std::abs(term);
            term = next;
        }

        // Проверка по контрольной формуле
        const long double control = x == 0 ? 0 : (x - std::sin(x)) / (x * x);
        if (!finished || !std::isfinite(sum) || !std::isfinite(control)) {
            std::printf("Ошибка вычисления\n");
        } else {
            int digits = eps < 1 ? static_cast<int>(std::ceil(-std::log10(eps))) : 0;
            if (digits > MAX_DIGITS) {
                digits = MAX_DIGITS;
            }
            std::printf("Сумма ряда          = %.*Lf\n", digits, sum);
            std::printf("Контрольная формула = %.*Lf\n", digits, control);
        }
    }
    return 0;
}
