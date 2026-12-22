#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double a;

    // Выходные данные
    double volume = 0;

    // Промежуточные данные
    double edge;

    // Ввод исходных данных
    cout << "Число параллелепипедов: ";
    cin >> n;
    cout << "Первое малое ребро: ";
    cin >> a;

    if (!cin || n <= 0 || a <= 0)
        cout << "Некорректные данные\n";
    else
    {
        // Объём параллелепипедов
        for (long long i = 1; i <= n; ++i)
        {
            edge = a / i;
            volume += 6 * edge * edge * edge;
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Общий объём = " << volume << endl;
    }
    return 0;
}
