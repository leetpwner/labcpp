#include <cmath>
#include <iostream>
using namespace std;

int main()
{
    // Входные данные
    double x1, r; // Полукруг
    double x2, s; // Равносторонний треугольник

    // Ввод исходных данных
    cout << "Полукруг (x1, r): ";
    cin >> x1 >> r;
    cout << "Равносторонний треугольник (x2, s): ";
    cin >> x2 >> s;

    if (!cin || r <= 0 || s <= 0)
        cout << "Некорректные данные\n";
    else
    {
        double d = abs(x1 - x2);
        double w = s / 2;
        double h = sqrt(3.0) * w;

        // Вложенность, внешнее касание и пересечение
        if (d + w <= r && hypot(d, h) <= r)
            cout << "Равносторонний треугольник вложен в полукруг\n";
        else if (d + hypot(r, r * (w / h)) <= w)
            cout << "Полукруг вложен в равносторонний треугольник\n";
        else if (d == r + w)
            cout << "Фигуры касаются\n";
        else if (d < r + w)
            cout << "Фигуры пересекаются\n";
        else
            cout << "Фигуры не пересекаются\n";
    }
    return 0;
}
