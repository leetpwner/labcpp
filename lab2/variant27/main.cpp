#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double rho, d, h;

    // Выходные данные
    double mass = 0;

    // Промежуточные данные
    double r;
    double outer;

    // Ввод исходных данных
    cout << "Количество стаканов: ";
    cin >> n;
    cout << "Плотность материала: ";
    cin >> rho;
    cout << "Толщина дна и стенки: ";
    cin >> d;
    cout << "Внешняя высота: ";
    cin >> h;

    if (!cin || n <= 0 || rho <= 0 || d <= 0 || h <= 0 || h <= d)
        cout << "Некорректные данные\n";
    else
    {
        // Масса цилиндрических стаканов
        const double pi = acos(-1.0);
        for (long long i = 1; i <= n; ++i)
        {
            r = (1 + i / 10.0) / 2;
            outer = r + d;
            mass += rho * pi * (outer * outer * h - r * r * (h - d));
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Общая масса = " << mass << endl;
    }
    return 0;
}
