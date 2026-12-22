#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double a, b, p;

    // Выходные данные
    double balance;

    // Ввод исходных данных
    cout << "Число лет: ";
    cin >> n;
    cout << "Начальный вклад: ";
    cin >> a;
    cout << "Ежегодный взнос: ";
    cin >> b;
    cout << "Годовая ставка в процентах: ";
    cin >> p;

    if (!cin || n <= 0 || a < 0 || b < 0 || p < 0)
        cout << "Некорректные данные\n";
    else
    {
        // Ежегодное пополнение вклада
        balance = a;
        for (long long i = 1; i <= n; ++i)
        {
            balance *= 1 + p / 100;
            balance += b;
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Сумма на счёте = " << balance << endl;
    }
    return 0;
}
