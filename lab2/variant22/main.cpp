#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double r, v, h;

    // Выходные данные
    double volume;

    // Промежуточные данные
    double radius;

    // Ввод исходных данных
    cout << "Число дисков: ";
    cin >> n;
    cout << "Радиус колышка: ";
    cin >> r;
    cout << "Объём колышка: ";
    cin >> v;
    cout << "Толщина диска: ";
    cin >> h;

    if (!cin || n <= 0 || r <= 0 || v <= 0 || h <= 0)
        cout << "Некорректные данные\n";
    else
    {
        // Объём игрушки из дисков
        const double pi = acos(-1.0);
        volume = v;
        for (long long i = 1; i <= n; ++i)
        {
            radius = r + i * h / 2;
            volume += pi * h * (radius * radius - r * r);
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Общий объём = " << volume << endl;
    }
    return 0;
}
