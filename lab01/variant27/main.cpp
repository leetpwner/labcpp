#include <cmath>
#include <iostream>
using namespace std;

int main()
{
    // Входные данные
    double x1, a, b; // Полуэллипс
    double x2, w, h; // Прямоугольный треугольник

    // Ввод исходных данных
    cout << "Полуэллипс (x1, a, b): ";
    cin >> x1 >> a >> b;
    cout << "Прямоугольный треугольник (x2, w, h): ";
    cin >> x2 >> w >> h;

    if (!cin || a <= 0 || b <= 0 || w <= 0 || h <= 0)
        cout << "Некорректные данные\n";
    else
    {
        double d = abs(x1 - x2);
        double u = x1 - x2 + w;

        // Вложенность, внешнее касание и пересечение
        if (d + w <= a && hypot((u) / a, h / b) <= 1)
            cout << "Прямоугольный треугольник вложен в полуэллипс\n";
        else if (u >= a && u + hypot(a, b * (w / h)) <= 2 * w)
            cout << "Полуэллипс вложен в прямоугольный треугольник\n";
        else if (d == a + w)
            cout << "Фигуры касаются\n";
        else if (d < a + w)
            cout << "Фигуры пересекаются\n";
        else
            cout << "Фигуры не пересекаются\n";
    }
    return 0;
}
