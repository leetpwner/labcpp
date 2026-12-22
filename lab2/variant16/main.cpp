#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double m;

    // Выходные данные
    double duration = 0;

    // Ввод исходных данных
    cout << "Число оборотов: ";
    cin >> n;
    cout << "Время первого оборота: ";
    cin >> m;

    if (!cin || n <= 0 || m <= 0)
        cout << "Некорректные данные\n";
    else
    {
        // Вращение диска
        for (long long i = 1; i <= n; ++i)
            duration += m * sqrt(i);

        // Вывод результатов
        cout << fixed << setprecision(2) << "Общее время = " << duration << endl;
    }
    return 0;
}
