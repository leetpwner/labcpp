#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double t;

    // Выходные данные
    double square = 0;

    // Промежуточные данные
    double minorAxis;
    long long c;

    // Ввод исходных данных
    cout << "Количество эллипсов: ";
    cin >> n;
    cout << "Большая ось: ";
    cin >> t;

    if (!cin || n <= 0 || t <= 0)
        cout << "Некорректные данные\n";
    else
    {
        // Площадь эллипсов
        const double pi = acos(-1.0);
        c = n + 2LL;
        for (long long i = 1; i <= n; ++i)
        {
            minorAxis = t / (c - i);
            square += pi * t * minorAxis / 4;
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Суммарная площадь = " << square << endl;
    }
    return 0;
}
