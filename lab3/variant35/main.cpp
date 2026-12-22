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

    if (count != 2 || !std::isfinite(x) || std::abs(x) > 1 ||
        !std::isfinite(eps) || eps <= 0) {
        std::printf("Некорректные данные\n");
    } else {
        const long double y = x == 0 ? 2 : std::atan(x) / x + std::cos(x);
        long double s = 0;
        long double u = 1;
        long double v = 1;
        bool finished = false;

        for (int i = 0; i < MAX_TERMS && !finished && std::isfinite(y); ++i) {
            if (i > 0) {
                u *= -x * x / ((2.0L * i - 1) * (2.0L * i));
                v *= -x * x * (2.0L * i - 1) / (2.0L * i + 1);
            }
            long double a = u + v;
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
