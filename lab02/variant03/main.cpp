#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double a, h, g;

    // Выходные данные
    double square = 0;
    double weight;

    // Промежуточные данные
    double side;

    // Ввод исходных данных
    cout << "Число квадратов: ";
    cin >> n;
    cout << "Сторона первого квадрата: ";
    cin >> a;
    cout << "Толщина: ";
    cin >> h;
    cout << "Удельный вес: ";
    cin >> g;

    if (!cin || n <= 0 || a <= 0 || h <= 0 || g <= 0)
        cout << "Некорректные данные\n";
    else
    {
        // Шаблон из квадратов
        for (long long i = 1; i <= n; ++i)
        {
            side = a / i;
            square += side * side;
        }
        weight = square * h * g;

        // Вывод результатов
        cout << fixed << setprecision(2) << "Суммарная площадь = " << square << endl;
        cout << "Общий вес = " << weight << endl;
    }
    return 0;
}
