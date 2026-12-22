#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n, m;
    double a, b, h;

    // Выходные данные
    double volume;

    // Ввод исходных данных
    cout << "Число групп: ";
    cin >> n;
    cout << "Множитель количества пустот: ";
    cin >> m;
    cout << "Длина: ";
    cin >> a;
    cout << "Ширина: ";
    cin >> b;
    cout << "Высота: ";
    cin >> h;

    if (!cin || n <= 0 || m <= 0 || a <= 0 || b <= 0 || h <= 0 || a < 1 || b < 1 || h < 1)
        cout << "Некорректные данные\n";
    else
    {
        // Объём пористого материала
        const double pi = acos(-1.0);
        volume = a * b * h;
        for (long long i = 1; i <= n; ++i)
            volume -= pi * m / (6.0 * i * i);

        // Вывод результатов
        if (volume <= 0)
            cout << "Некорректные данные\n";
        else
            cout << fixed << setprecision(2) << "Объём материала = " << volume << endl;
    }
    return 0;
}
