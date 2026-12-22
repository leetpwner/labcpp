#include <cmath>
#include <iostream>
using namespace std;

int main()
{
    // Входные данные
    double x1, a, b; // Полуэллипс
    double x2, s; // Квадрат

    // Ввод исходных данных
    cout << "Полуэллипс (x1, a, b): ";
    cin >> x1 >> a >> b;
    cout << "Квадрат (x2, s): ";
    cin >> x2 >> s;

    if (!cin || a <= 0 || b <= 0 || s <= 0)
        cout << "Некорректные данные\n";
    else
    {
        double d = abs(x1 - x2);
        double w = s / 2;
        double h = s;

        // Вложенность, внешнее касание и пересечение
        if (hypot((d + w) / a, h / b) <= 1)
            cout << "Квадрат вложен в полуэллипс\n";
        else if (d + a <= w && b <= h)
            cout << "Полуэллипс вложен в квадрат\n";
        else if (d == a + w)
            cout << "Фигуры касаются\n";
        else if (d < a + w)
            cout << "Фигуры пересекаются\n";
        else
            cout << "Фигуры не пересекаются\n";
    }
    return 0;
}
