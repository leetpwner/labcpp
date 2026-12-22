#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double h, r, t, g;

    // Выходные данные
    double weight = 0;

    // Промежуточные данные
    double radius;

    // Ввод исходных данных
    cout << "Число резервуаров: ";
    cin >> n;
    cout << "Высота: ";
    cin >> h;
    cout << "Первый радиус: ";
    cin >> r;
    cout << "Толщина листа: ";
    cin >> t;
    cout << "Удельный вес: ";
    cin >> g;

    if (!cin || n <= 0 || h <= 0 || r <= 0 || t <= 0 || g <= 0)
        cout << "Некорректные данные\n";
    else
    {
        // Вес металла для резервуаров
        const double pi = acos(-1.0);
        for (long long i = 1; i <= n; ++i)
        {
            radius = r * sqrt(i);
            weight += 2 * pi * radius * (h + radius) * t * g;
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Общий вес = " << weight << endl;
    }
    return 0;
}
