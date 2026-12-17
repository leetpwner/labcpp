#include <cmath>
#include <cstdio>

int main() {
    const int maxSteps = 100000;
    long double x, eps;
    std::printf("Введите x и точность: ");
    if (std::scanf("%Lf %Lf", &x, &eps) != 2 || !std::isfinite(x) ||
        !std::isfinite(eps) || eps <= 0) {
        std::printf("Некорректные данные\n");
    } else {
        long double sum = 0;
        long double term = x / 6;
        bool finished = false;
        for (int i = 1; i <= maxSteps && !finished && std::isfinite(term); ++i) {
            sum += term;
            const long double next = -term * x * x / ((2 * i + 2LL) * (2 * i + 3LL));
            finished = std::abs(next) < eps && std::abs(next) <= std::abs(term);
            term = next;
        }

        const long double control = x == 0 ? 0 : (x - std::sin(x)) / (x * x);
        if (!finished || !std::isfinite(sum) || !std::isfinite(control)) {
            std::printf("Ошибка вычисления\n");
        } else {
            int digits = eps < 1 ? static_cast<int>(std::ceil(-std::log10(eps))) : 0;
            if (digits > 18) {
                digits = 18;
            }
            std::printf("Сумма ряда: %.*Lf\n", digits, sum);
            std::printf("Контрольное значение: %.*Lf\n", digits, control);
        }
    }
    return 0;
}
