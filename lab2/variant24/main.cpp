#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double a, h;

    // Выходные данные
    double square;

    // Промежуточные данные
    double diameter;

    // Ввод исходных данных
    cout << "Число вырезов: ";
    cin >> n;
    cout << "Сторона квадрата: ";
    cin >> a;
    cout << "Первый диаметр: ";
    cin >> h;

    if (!cin || n <= 0 || a <= 0 || h <= 0 || n * h > a)
        cout << "Некорректные данные\n";
    else
    {
        // Квадратный шаблон с вырезами
        const double pi = acos(-1.0);
        square = a * a;
        for (long long i = 1; i <= n; ++i)
        {
            diameter = i * h;
            square -= pi * diameter * diameter / 4;
        }

        // Вывод результатов
        if (square <= 0)
            cout << "Некорректные данные\n";
        else
            cout << fixed << setprecision(2) << "Площадь шаблона = " << square << endl;
    }
    return 0;
}
