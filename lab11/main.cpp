#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>

using Function = double (*)(double);
const int MAX_STEPS = 100;

double f17(double x) {
    return std::sqrt(std::log(7.9) + std::exp(-x) - x * x / 11) - x;
}

double f19(double x) {
    return std::sqrt(1 - x * x / 4 + 4 * std::exp(-x - 1.5) - 2.0 / 3) - x;
}

double derivative17(double x) {
    return (-std::exp(-x) - 2 * x / 11) / (2 * (f17(x) + x)) - 1;
}

double derivative19(double x) {
    return (-x / 2 - 4 * std::exp(-x - 1.5)) / (2 * (f19(x) + x)) - 1;
}

double iterate(Function f, double a, double b, double eps) {
    double x = (a + b) / 2;
    for (int i = 0; i < MAX_STEPS && std::abs(f(x)) > eps; ++i) {
        x += f(x) / 2;
    }
    return x;
}

double secant(Function f, double a, double b, double eps) {
    double previous = a;
    double x = b;
    double previousValue = f(previous);
    double value = f(x);
    for (int i = 0; i < MAX_STEPS && std::abs(value) > eps; ++i) {
        const double difference = value - previousValue;
        if (difference == 0) {
            break;
        }
        const double next = x - value * (x - previous) / difference;
        previous = x;
        previousValue = value;
        x = next;
        value = f(x);
    }
    return x;
}

double newton(Function f, Function derivative, double b, double eps) {
    double x = b;
    for (int i = 0; i < MAX_STEPS && std::abs(f(x)) > eps; ++i) {
        x -= f(x) / derivative(x);
    }
    return x;
}

void printRoot(const char name[], Function f, double x, double a, double b, double eps) {
    std::cout << name;
    if (x >= a && x <= b && std::abs(f(x)) <= eps) {
        std::cout << std::fixed << " x = " << x
                  << std::scientific << ", f(x) = " << f(x) << '\n';
    } else {
        std::cout << " Точность не достигнута.\n";
    }
}

void solve(Function f, Function derivative, double a, double b, double eps) {
    if (a > b || f(a) < 0 || f(b) > 0) {
        std::cout << "На отрезке нет корня.\n";
    } else {
        printRoot("Простые итерации", f, iterate(f, a, b, eps), a, b, eps);
        printRoot("Секущие", f, secant(f, a, b, eps), a, b, eps);
        printRoot("Ньютон", f, newton(f, derivative, b, eps), a, b, eps);
    }
}

int main() {
    double a, b, eps;
    int status = 1;
    if (!(std::cin >> a >> b >> eps) || !std::isfinite(a) || !std::isfinite(b)
        || a >= b || !std::isfinite(eps) || eps <= 0) {
        std::cerr << "Нужны конечные a < b и положительная точность.\n";
    } else {
        int digits = 1;
        for (double scale = 1; eps * scale < 1 && digits < 16; scale *= 10) {
            ++digits;
        }
        std::cout << std::setprecision(digits);
        const double tolerance = eps / 4;
        std::cout << "Функция 17\n";
        solve(f17, derivative17, std::max(a, 1.0), std::min(b, 2.0), tolerance);
        std::cout << "Функция 19\n";
        solve(f19, derivative19, std::max(a, 0.0), std::min(b, 1.0), tolerance);
        status = 0;
    }
    return status;
}
