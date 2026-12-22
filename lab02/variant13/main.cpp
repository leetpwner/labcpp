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
    long long k;

    // Ввод исходных данных
    cout << "Число многоугольников: ";
    cin >> n;
    cout << "Длина стороны: ";
    cin >> a;

    if (!cin || n <= 0 || a <= 0)
        cout << "Некорректные данные\n";
    else
    {
        // Площади правильных многоугольников
        const double pi = acos(-1.0);
        for (long long i = 1; i <= n; ++i)
        {
            k = i + 2;
            square += k * a * a / (4 * tan(pi / k));
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Суммарная площадь = " << square << endl;
    }
    return 0;
}
