#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;

    // Выходные данные
    double distance = 0;

    // Промежуточные данные
    double angle;

    // Ввод исходных данных
    cout << "Конечная целая абсцисса: ";
    cin >> n;

    if (!cin || n <= 0)
        cout << "Некорректные данные\n";
    else
    {
        // Длина ломаной
        const double pi = acos(-1.0);
        for (long long i = 1; i <= n; ++i)
        {
            angle = (i - 1) * pi / (2 * n);
            distance += 1 / cos(angle);
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Общий путь = " << distance << endl;
    }
    return 0;
}
