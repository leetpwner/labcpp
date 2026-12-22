#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double d, g;

    // Выходные данные
    double mass = 0;

    // Промежуточные данные
    double x;

    // Ввод исходных данных
    cout << "Число слоёв: ";
    cin >> n;
    cout << "Внутренний диаметр: ";
    cin >> d;
    cout << "Плотность первого слоя: ";
    cin >> g;

    if (!cin || n <= 0 || d <= 0 || g <= 0)
        cout << "Некорректные данные\n";
    else
    {
        // Масса сферической оболочки
        const double pi = acos(-1.0);
        for (long long i = 1; i <= n; ++i)
        {
            x = d + i - 1;
            mass += pi * (3 * x * x + 3 * x + 1) * g / (6 * i);
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Общая масса = " << mass << endl;
    }
    return 0;
}
