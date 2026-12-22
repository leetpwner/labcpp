#include <cmath>
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double a;

    // Выходные данные
    double perimeter = 0;
    double average;

    // Ввод исходных данных
    cout << "Число сторон: ";
    cin >> n;
    cout << "Первая сторона: ";
    cin >> a;

    if (!cin || a <= 0 || n < 3)
        cout << "Некорректные данные\n";
    else
    {
        // Периметр и средняя длина стороны
        for (long long i = 1; i <= n; ++i)
            perimeter += a * sqrt(i);
        average = perimeter / n;

        // Вывод результатов
        cout << fixed << setprecision(2) << "Периметр = " << perimeter << endl;
        cout << "Средняя длина = " << average << endl;
    }
    return 0;
}
