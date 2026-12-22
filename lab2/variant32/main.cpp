#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    int n;
    double s, r, p;

    // Выходные данные
    double balance;

    // Ввод исходных данных
    cout << "Число месяцев: ";
    cin >> n;
    cout << "Начальная сумма: ";
    cin >> s;
    cout << "Ежемесячный взнос: ";
    cin >> r;
    cout << "Месячная ставка в процентах: ";
    cin >> p;

    if (!cin || n <= 0 || s < 0 || r < 0 || p < 0)
        cout << "Некорректные данные\n";
    else
    {
        // Ежемесячное пополнение счёта
        balance = s;
        for (long long i = 1; i <= n; ++i)
        {
            balance += r;
            balance *= 1 + p / 100;
        }

        // Вывод результатов
        cout << fixed << setprecision(2) << "Сумма на счёте = " << balance << endl;
    }
    return 0;
}
