#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double a, b;

    // Выходные данные
    double average;

    // Промежуточные данные
    double price;
    double total;

    // Ввод исходных данных
    cout << "Количество лет: ";
    cin >> n;
    cout << "Начальная стоимость: ";
    cin >> a;
    cout << "Снижение за первый год: ";
    cin >> b;

    if (!cin || n <= 0 || a <= 0 || b < 0)
        cout << "Некорректные данные\n";
    else
    {
        // Средняя стоимость оборудования
        price = a;
        total = 0;
        for (long long i = 1; i <= n; ++i)
        {
            price -= b / i;
            total += price;
        }
        average = total / n;

        // Вывод результатов
        if (price < 0)
            cout << "Некорректные данные\n";
        else
            cout << fixed << setprecision(2) << "Средняя стоимость = " << average << endl;
    }
    return 0;
}
