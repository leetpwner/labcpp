#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double p;

    // Выходные данные
    long long cubes = 0;
    double weight;

    // Ввод исходных данных
    cout << "Количество слоёв: ";
    cin >> n;
    cout << "Вес кубика: ";
    cin >> p;

    if (!cin || n <= 0 || p <= 0 || n > 3024616)
        cout << "Некорректные данные\n";
    else
    {
        // Пирамида из кубиков
        for (long long i = 1; i <= n; ++i)
            cubes += i * i;
        weight = cubes * p;

        // Вывод результатов
        cout << "Количество кубиков = " << cubes << endl;
        cout << fixed << setprecision(2) << "Общий вес = " << weight << endl;
    }
    return 0;
}
