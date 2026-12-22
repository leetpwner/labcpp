#include <cmath>
#include <iostream>
using namespace std;

int main()
{
    // Входные данные
    double x1, a, b; // Полуэллипс
    double x2, w, h; // Ромб

    // Ввод исходных данных
    cout << "Полуэллипс (x1, a, b): ";
    cin >> x1 >> a >> b;
    cout << "Ромб (x2, w, h): ";
    cin >> x2 >> w >> h;

    if (!cin || a <= 0 || b <= 0 || w <= 0 || h <= 0)
        cout << "Некорректные данные\n";
    else
    {
        double d = abs(x1 - x2);

        if (x1 == x2)
            cout << "Фигуры концентричны\n";

        // Вложенность, внешнее касание и пересечение
        if (d + hypot(a, b * (w / h)) <= w)
            cout << "Полуэллипс вложен в ромб\n";
        else if (d == a + w)
            cout << "Фигуры касаются\n";
        else if (d < a + w)
            cout << "Фигуры пересекаются\n";
        else
            cout << "Фигуры не пересекаются\n";
    }
    return 0;
}
