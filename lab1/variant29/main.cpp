#include <cmath>
#include <iostream>
using namespace std;

int main()
{
    // Входные данные
    double x1, a, b; // Полуэллипс
    double x2, w; // Полоса

    // Ввод исходных данных
    cout << "Полуэллипс (x1, a, b): ";
    cin >> x1 >> a >> b;
    cout << "Полоса (x2, w): ";
    cin >> x2 >> w;

    if (!cin || a <= 0 || b <= 0 || w <= 0)
        cout << "Некорректные данные\n";
    else
    {
        double d = abs(x1 - x2);

        // Вложенность, внешнее касание и пересечение
        if (d + a <= w)
            cout << "Полуэллипс вложен в полосу\n";
        else if (d == a + w)
            cout << "Фигуры касаются\n";
        else if (d < a + w)
            cout << "Фигуры пересекаются\n";
        else
            cout << "Фигуры не пересекаются\n";
    }
    return 0;
}
