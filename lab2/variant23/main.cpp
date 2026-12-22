#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double a, b;

    // Выходные данные
    double distance = 0;
    double average;

    // Промежуточные данные
    double y;

    // Ввод исходных данных
    cout << "Число точек: ";
    cin >> n;
    cout << "Коэффициент параболы: ";
    cin >> a;
    cout << "Свободный член: ";
    cin >> b;

    if (!cin || n <= 0 || a == 0)
        cout << "Некорректные данные\n";
    else
    {
        // Расстояния до точек параболы
        for (long long i = 1; i <= n; ++i)
        {
            y = a * i * i + b;
            distance += hypot(i, y);
        }
        average = distance / n;

        // Вывод результатов
        cout << fixed << setprecision(2) << "Сумма расстояний = " << distance << endl;
        cout << "Среднее расстояние = " << average << endl;
    }
    return 0;
}
