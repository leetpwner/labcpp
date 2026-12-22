#include <cmath>
#include <iostream>
using namespace std;

int main()
{
    // Входные данные
    double x1, r; // Круг
    double x2, w, h; // Прямоугольный треугольник

    // Ввод исходных данных
    cout << "Круг (x1, r): ";
    cin >> x1 >> r;
    cout << "Прямоугольный треугольник (x2, w, h): ";
    cin >> x2 >> w >> h;

    if (!cin || r <= 0 || w <= 0 || h <= 0)
        cout << "Некорректные данные\n";
    else
    {
        double d = abs(x1 - x2);
        double u = x1 - x2 + w;

        // Вложенность, внешнее касание и пересечение
        if (d + w <= r && hypot(u, h) <= r)
            cout << "Прямоугольный треугольник вложен в круг\n";
        else if (d == r + w)
            cout << "Фигуры касаются\n";
        else if (d < r + w)
            cout << "Фигуры пересекаются\n";
        else
            cout << "Фигуры не пересекаются\n";
    }
    return 0;
}
