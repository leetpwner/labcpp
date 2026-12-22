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

    if (count != 2 || !std::isfinite(x) || x <= -1 || x > 1 ||
        !std::isfinite(eps) || eps <= 0) {
        std::printf("Некорректные данные\n");
    } else {
        const long double y = x + 1 - std::acos(-1.0L) * std::acos(-1.0L) / 12 - std::log1p(x);
        long double s = 0;
        long double u = x * x / 2;
        long double v = 0.25L;
        bool finished = false;

        for (int i = 1; i <= MAX_TERMS && !finished && std::isfinite(y); ++i) {
            if (i > 1) {
                u *= -x * i / (i + 1);
                v *= -1.0L * i * i / ((i + 1) * (i + 1));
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
