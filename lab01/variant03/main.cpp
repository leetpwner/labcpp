#include <cmath>
#include <iostream>
using namespace std;

int main()
{
    // Входные данные
    double x1, r; // Круг
    double x2, s; // Квадрат

    // Ввод исходных данных
    cout << "Круг (x1, r): ";
    cin >> x1 >> r;
    cout << "Квадрат (x2, s): ";
    cin >> x2 >> s;

    if (!cin || r <= 0 || s <= 0)
        cout << "Некорректные данные\n";
    else
    {
        double d = abs(x1 - x2);
        double w = s / 2;
        double h = w;

        if (x1 == x2)
            cout << "Фигуры концентричны\n";

        // Вложенность, внешнее касание и пересечение
        if (hypot(d + w, h) <= r)
            cout << "Квадрат вложен в круг\n";
        else if (d + r <= w && r <= h)
            cout << "Круг вложен в квадрат\n";
        else if (d == r + w)
            cout << "Фигуры касаются\n";
        else if (d < r + w)
            cout << "Фигуры пересекаются\n";
        else
            cout << "Фигуры не пересекаются\n";
    }
    return 0;
}
