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
    double perimeter = 0;

    // Промежуточные данные
    double side;

    // Ввод исходных данных
    cout << "Число шестиугольников: ";
    cin >> n;
    cout << "Первая сторона: ";
    cin >> a;

    if (!cin || n <= 0 || a <= 0)
        cout << "Некорректные данные\n";
    else
    {
        // Правильные шестиугольники
        for (long long i = 1; i <= n; ++i)
        {
            side = a * sqrt(i);
            square += 3 * sqrt(3.0) * side * side / 2;
            perimeter += 6 * side;
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Суммарная площадь = " << square << endl;
        cout << "Сумма периметров = " << perimeter << endl;
    }
    return 0;
}
