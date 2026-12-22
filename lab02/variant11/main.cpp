#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double r;

    // Выходные данные
    double square = 0;

    // Промежуточные данные
    double radius;

    // Ввод исходных данных
    cout << "Число колец: ";
    cin >> n;
    cout << "Внутренний радиус: ";
    cin >> r;

    if (!cin || n <= 0 || r <= 0 || r >= 5)
        cout << "Некорректные данные\n";
    else
    {
        // Площадь колец
        const double pi = acos(-1.0);
        for (long long i = 1; i <= n; ++i)
        {
            radius = 5.0 * i;
            square += pi * (radius * radius - r * r);
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Суммарная площадь = " << square << endl;
    }
    return 0;
}
