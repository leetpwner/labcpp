#include <locale.h>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double h, a, b;

    // Выходные данные
    double square = 0;

    // Промежуточные данные
    double bi;

    setlocale(LC_ALL, "rus");

    // Ввод исходных данных
    cout << "Введите количество треугольников: ";
    cin >> n;
    cout << "Введите высоту треугольников: ";
    cin >> h;
    cout << "Введите величины A и B: ";
    cin >> a >> b;

    if (!cin || n <= 0 || h <= 0 || a <= 0 || b <= 0)
        cout << "Некорректные данные\n";
    else
    {
        // Площади треугольников
        bi = b;
        for (int i = 0; i < n; ++i, bi *= b)
            square += h * a * bi / 2;

        // Вывод результатов
        cout << fixed << setprecision(2) << "Суммарная площадь = " << square << endl;
    }
    return 0;
}
