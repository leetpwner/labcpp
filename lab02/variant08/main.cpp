#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double h;

    // Выходные данные
    double volume = 0;

    // Промежуточные данные
    double radius;

    // Ввод исходных данных
    cout << "Число цилиндров: ";
    cin >> n;
    cout << "Высота: ";
    cin >> h;

    if (!cin || n <= 0 || h <= 0)
        cout << "Некорректные данные\n";
    else
    {
        // Объём цилиндров
        const double pi = acos(-1.0);
        for (long long i = 1; i <= n; ++i)
        {
            radius = 3.0 * i;
            volume += pi * radius * radius * h;
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Общий объём = " << volume << endl;
    }
    return 0;
}
