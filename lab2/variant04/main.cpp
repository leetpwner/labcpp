#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double a;

    // Выходные данные
    double square = 0;

    // Промежуточные данные
    double height;

    // Ввод исходных данных
    cout << "Количество треугольников: ";
    cin >> n;
    cout << "Боковая сторона: ";
    cin >> a;

    if (!cin || n <= 0 || a <= 0 || sqrt(n) >= 2 * a)
        cout << "Некорректные данные\n";
    else
    {
        // Треугольники с одинаковыми боковыми сторонами
        for (long long i = 1; i <= n; ++i)
        {
            height = sqrt(a * a - i / 4.0);
            square += sqrt(i) * height / 2;
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Суммарная площадь = " << square << endl;
    }
    return 0;
}
