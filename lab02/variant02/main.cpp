#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double r;

    // Выходные данные
    double perimeter = 0;

    // Промежуточные данные
    double angle;

    // Ввод исходных данных
    cout << "Число сторон: ";
    cin >> n;
    cout << "Радиус окружности: ";
    cin >> r;

    if (!cin || r <= 0 || n < 3)
        cout << "Некорректные данные\n";
    else
    {
        // Периметр вписанного многоугольника
        const double pi = acos(-1.0);
        for (long long i = 1; i <= n; ++i)
        {
            angle = 4 * pi * i / (n * (n + 1.0));
            perimeter += 2 * r * sin(angle / 2);
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Периметр = " << perimeter << endl;
    }
    return 0;
}
