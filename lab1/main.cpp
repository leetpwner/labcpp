#include <algorithm>
#include <cmath>
#include <iostream>

int main() {
    double a, b, x1, r, x2;
    std::cout << "Введите a, b, x1, r, x2: ";
    if (!(std::cin >> a >> b >> x1 >> r >> x2) || a <= 0 || b <= 0 || r <= 0) {
        std::cout << "Некорректные данные\n";
    } else {
        const double offset = x1 - x2;
        const bool fits = std::hypot(offset, b) <= r && std::abs(offset + a) <= r;
        const double left = std::max(offset, -r);
        const double right = std::min(offset + a, r);
        std::cout << "Прямоугольный треугольник " << (fits ? "" : "не ")
                  << "помещается в полукруг\n";

        if (left < right) {
            std::cout << "Фигуры пересекаются\n";
        } else if (left == right) {
            std::cout << "Фигуры касаются\n";
        } else {
            std::cout << "Фигуры не имеют общих точек\n";
        }
    }
    return 0;
}
