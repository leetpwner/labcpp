#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double p;

    // Выходные данные
    double distance = 0;

    // Ввод исходных данных
    cout << "Число секунд: ";
    cin >> n;
    cout << "Путь за первую секунду: ";
    cin >> p;

    if (!cin || n <= 0 || p <= 0)
        cout << "Некорректные данные\n";
    else
    {
        // Путь тела
        for (long long i = 1; i <= n; ++i)
            distance += p * sqrt(i);

        // Вывод результатов
        cout << fixed << setprecision(2) << "Общий путь = " << distance << endl;
    }
    return 0;
}
