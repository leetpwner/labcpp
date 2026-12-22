#include <cmath>
#include <cstdio>

int main() {
    const int MAX_TERMS = 1000000;
    double x, eps;

    std::printf("Введите аргумент: ");
    int count = std::scanf("%lf", &x);
    if (count == 1) {
        std::printf("Введите точность: ");
        count += std::scanf("%lf", &eps);
    }

    if (count != 2 || !std::isfinite(x) || std::abs(x) > 1 ||
        !std::isfinite(eps) || eps <= 0) {
        std::printf("Некорректные данные\n");
    } else {
        double a = x;
        double s = a;
        for (int i = 2; std::abs(a) >= eps && i <= MAX_TERMS; ++i) {
            a *= -x * (3 * i - 4) / (3 * i);
            s += a;
        }

        if (std::abs(a) >= eps) {
            std::printf("Превышен лимит слагаемых\n");
        } else {
            double y = 3 * std::cbrt(1 + x) - 3;
            int digits = eps < 1 ? static_cast<int>(-std::floor(std::log10(eps))) : 0;
            std::printf("Сумма ряда          = %.*f\n", digits, s);
            std::printf("Контрольная формула = %.*f\n", digits, y);
        }
    }
    return 0;
}
