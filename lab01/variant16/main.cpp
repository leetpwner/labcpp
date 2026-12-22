#include <cmath>
#include <iostream>
using namespace std;

int main()
{
    // Входные данные
    double x1, r; // Полукруг
    double x2, w, h; // Ромб

    // Ввод исходных данных
    cout << "Полукруг (x1, r): ";
    cin >> x1 >> r;
    cout << "Ромб (x2, w, h): ";
    cin >> x2 >> w >> h;

    if (!cin || r <= 0 || w <= 0 || h <= 0)
        cout << "Некорректные данные\n";
    else
    {
        double d = abs(x1 - x2);

        if (x1 == x2)
            cout << "Фигуры концентричны\n";

        // Вложенность, внешнее касание и пересечение
        if (d + hypot(r, r * (w / h)) <= w)
            cout << "Полукруг вложен в ромб\n";
        else if (d == r + w)
            cout << "Фигуры касаются\n";
        else if (d < r + w)
            cout << "Фигуры пересекаются\n";
        else
            cout << "Фигуры не пересекаются\n";
    }
    return 0;
}
