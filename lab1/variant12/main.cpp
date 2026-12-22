#include <cmath>
#include <iostream>
using namespace std;

int main()
{
    // Входные данные
    double x1, a, b; // Эллипс
    double x2, s; // Равносторонний треугольник

    // Ввод исходных данных
    cout << "Эллипс (x1, a, b): ";
    cin >> x1 >> a >> b;
    cout << "Равносторонний треугольник (x2, s): ";
    cin >> x2 >> s;

    if (!cin || a <= 0 || b <= 0 || s <= 0)
        cout << "Некорректные данные\n";
    else
    {
        double d = abs(x1 - x2);
        double w = s / 2;
        double h = sqrt(3.0) * w;

        // Вложенность, внешнее касание и пересечение
        if (d + w <= a && hypot((d) / a, h / b) <= 1)
            cout << "Равносторонний треугольник вложен в эллипс\n";
        else if (d == a + w)
            cout << "Фигуры касаются\n";
        else if (d < a + w)
            cout << "Фигуры пересекаются\n";
        else
            cout << "Фигуры не пересекаются\n";
    }
    return 0;
}
