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
    double side;

    // Ввод исходных данных
    cout << "Количество треугольников: ";
    cin >> n;
    cout << "Основание: ";
    cin >> a;

    if (!cin || n <= 0 || a <= 0)
        cout << "Некорректные данные\n";
    else
    {
        // Треугольники с общим основанием
        for (long long i = 1; i <= n; ++i)
        {
            side = a + i;
            square += a * sqrt(side * side - a * a / 4) / 2;
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Суммарная площадь = " << square << endl;
    }
    return 0;
}
