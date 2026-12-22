#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Входные данные
    double z;

    // Выходные данные
    double balance = 0;

    // Ввод исходных данных
    cout << "Ежемесячная зарплата: ";
    cin >> z;

    if (!cin || z < 0)
        cout << "Некорректные данные\n";
    else
    {
        // Годовые накопления
        for (int i = 1; i <= 12; ++i)
            balance += z / (i + 1);

        // Вывод результатов
        cout << fixed << setprecision(2) << "Сумма на счёте = " << balance << endl;
    }
    return 0;
}
