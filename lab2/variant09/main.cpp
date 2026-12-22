#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double p, m;

    // Выходные данные
    double duration = 0;

    // Ввод исходных данных
    cout << "Количество этапов: ";
    cin >> n;
    cout << "Параметр времени: ";
    cin >> p;
    cout << "Параметр знаменателя: ";
    cin >> m;

    if (!cin || n <= 0 || p <= 0 || m <= 0 || m <= n)
        cout << "Некорректные данные\n";
    else
    {
        // Время производства изделия
        for (long long i = 1; i <= n; ++i)
            duration += p / (m - i);

        // Вывод результатов
        cout << fixed << setprecision(2) << "Общее время = " << duration << endl;
    }
    return 0;
}
