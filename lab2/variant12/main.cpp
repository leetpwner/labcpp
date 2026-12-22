#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double b;

    // Выходные данные
    double square = 0;

    // Промежуточные данные
    double leg;

    // Ввод исходных данных
    cout << "Количество треугольников: ";
    cin >> n;
    cout << "Первый большой катет: ";
    cin >> b;

    if (!cin || n <= 0 || b <= 0 || b <= n)
        cout << "Некорректные данные\n";
    else
    {
        // Площади прямоугольных треугольников
        for (long long i = 1; i <= n; ++i)
        {
            leg = b / i;
            square += leg * sqrt(leg) / 2;
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Суммарная площадь = " << square << endl;
    }
    return 0;
}
