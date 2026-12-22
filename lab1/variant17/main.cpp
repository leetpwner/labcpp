#include <cmath>
#include <iostream>
using namespace std;

int main()
{
    // Входные данные
    double x1, r; // Полукруг
    double x2, s; // Квадрат

    // Ввод исходных данных
    cout << "Полукруг (x1, r): ";
    cin >> x1 >> r;
    cout << "Квадрат (x2, s): ";
    cin >> x2 >> s;

    if (!cin || r <= 0 || s <= 0)
        cout << "Некорректные данные\n";
    else
    {
        double d = abs(x1 - x2);
        double w = s / 2;
        double h = s;

        // Вложенность, внешнее касание и пересечение
        if (hypot(d + w, h) <= r)
            cout << "Квадрат вложен в полукруг\n";
        else if (d + r <= w && r <= h)
            cout << "Полукруг вложен в квадрат\n";
        else if (d == r + w)
            cout << "Фигуры касаются\n";
        else if (d < r + w)
            cout << "Фигуры пересекаются\n";
        else
            cout << "Фигуры не пересекаются\n";
    }
    return 0;
}
