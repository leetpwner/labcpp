#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double a, b, h, rho;

    // Выходные данные
    double mass;

    // Промежуточные данные
    double diameter;
    double holes;

    // Ввод исходных данных
    cout << "Число отверстий: ";
    cin >> n;
    cout << "Длина в см: ";
    cin >> a;
    cout << "Ширина в см: ";
    cin >> b;
    cout << "Высота в см: ";
    cin >> h;
    cout << "Плотность в г/см³: ";
    cin >> rho;

    if (!cin || n <= 0 || a <= 0 || b <= 0 || h <= 0 || rho <= 0 || n + 4.0 > a || n + 4.0 > b)
        cout << "Некорректные данные\n";
    else
    {
        // Заготовка с отверстиями
        const double pi = acos(-1.0);
        holes = 0;
        for (long long i = 1; i <= n; ++i)
        {
            diameter = i + 4.0;
            holes += pi * diameter * diameter / 4;
        }
        mass = (a * b - holes) * h * rho;

        // Вывод результатов
        if (mass <= 0)
            cout << "Некорректные данные\n";
        else
            cout << fixed << setprecision(2) << "Масса заготовки в г = " << mass << endl;
    }
    return 0;
}
