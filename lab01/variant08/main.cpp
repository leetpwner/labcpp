#include <cmath>
#include <iostream>
using namespace std;

int main()
{
    // Входные данные
    double x1, r; // Круг
    double x2, w; // Полоса

    // Ввод исходных данных
    cout << "Круг (x1, r): ";
    cin >> x1 >> r;
    cout << "Полоса (x2, w): ";
    cin >> x2 >> w;

    if (!cin || r <= 0 || w <= 0)
        cout << "Некорректные данные\n";
    else
    {
        double d = abs(x1 - x2);

        // Вложенность, внешнее касание и пересечение
        if (d + r <= w)
            cout << "Круг вложен в полосу\n";
        else if (d == r + w)
            cout << "Фигуры касаются\n";
        else if (d < r + w)
            cout << "Фигуры пересекаются\n";
        else
            cout << "Фигуры не пересекаются\n";
    }
    return 0;
}
