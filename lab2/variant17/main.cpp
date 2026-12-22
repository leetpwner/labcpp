#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    double r;

    // Выходные данные
    double square = 0;

    // Промежуточные данные
    double angle;
    double chord;
    double height;

    // Ввод исходных данных
    cout << "Радиус окружности: ";
    cin >> r;

    if (!cin || r <= 0 || !isfinite(r))
        cout << "Некорректные данные\n";
    else
    {
        // Площадь неправильного десятиугольника
        const double pi = acos(-1.0);
        for (int i = 1; i <= 10; ++i)
        {
            angle = 2 * pi * i / 55;
            chord = 2 * r * sin(angle / 2);
            height = r * cos(angle / 2);
            square += chord * height / 2;
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Площадь многоугольника = " << square << endl;
    }
    return 0;
}
