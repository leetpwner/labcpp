#include <cmath>
#include <cstdio>

int main() {
    const int MAX_TERMS = 1000000;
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
        const long double y = x == 0 ? 0 : (2 - std::sin(x) - std::cos(x) - std::exp(-x)) / (2 * x * x);
        long double s = 0;
        long double u = x / 24;
        bool finished = false;

        for (int i = 1; i <= MAX_TERMS && !finished && std::isfinite(y); ++i) {
            if (i > 1) {
                u *= x * x * x * x / ((4.0L * i - 3) * (4.0L * i - 2) * (4.0L * i - 1) * (4.0L * i));
            }
            long double a = u * (4.0L * i - x);
            s += a;
            finished = std::abs(a) < eps && std::abs(s - y) < eps;
        }

        if (!finished) {
            std::printf("Ошибка вычисления\n");
        } else {
            int digits = eps < 1 ? static_cast<int>(-std::floor(std::log10(eps))) : 0;
            std::printf("Сумма ряда          = %.*Lf\n", digits, s);
            std::printf("Контрольная формула = %.*Lf\n", digits, y);
        }
    }
    return 0;
}
