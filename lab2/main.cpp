#include <cmath>
#include <iomanip>
#include <iostream>

int main() {
    double r;
    std::cout << "Введите радиус окружности: ";
    if (!(std::cin >> r) || !std::isfinite(r) || r <= 0) {
        std::cout << "Некорректные данные\n";
    } else {
        const double pi = std::acos(-1.0);
        double area = 0;
        for (int i = 1; i <= 10; ++i) {
            const double angle = 2 * pi * i / 55;
            area += r * r * std::sin(angle) / 2;
        }
        std::cout << "Площадь многоугольника: " << std::setprecision(12) << area << '\n';
    }
    return 0;
}
