#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>

double f15(double x) {
    return (std::pow(x, 1.0 / 7) - std::log(x + 0.3)) / std::sqrt(x + 1) - x;
}

double f21(double x) {
    return std::log(20 / std::sqrt(0.009)) - 3 * std::cosh(x / 3) - x;
}

double derivative15(double x) {
    const double root = std::pow(x, 1.0 / 7);
    const double numerator = root - std::log(x + 0.3);
    const double slope = root / (7 * x) - 1 / (x + 0.3);
    return (slope - numerator / (2 * (x + 1))) / std::sqrt(x + 1) - 1;
}

double derivative21(double x) {
    return -std::sinh(x / 3) - 1;
}

double iterate(double (*f)(double), double a, double b, double eps) {
    const double step = f(a) < f(b) ? -0.25 : 0.5;
    double x = (a + b) / 2;
    for (int i = 0; i < 100 && std::abs(f(x)) > eps; ++i) {
        x += step * f(x);
    }
    return x;
}

double secant(double (*f)(double), double a, double b, double eps) {
    double previous = a;
    double x = b;
    double previousValue = f(previous);
    double value = f(x);
    for (int i = 0; i < 100 && std::abs(value) > eps; ++i) {
        const double difference = value - previousValue;
        if (difference == 0) {
            break;
        }
        const double next = x - value * (x - previous) / difference;
        previous = x;
        previousValue = value;
        x = std::clamp(next, a, b);
        value = f(x);
    }
    return x;
}

double newton(double (*f)(double), double (*derivative)(double), double a, double b, double eps) {
    double x = b;
    for (int i = 0; i < 100 && std::abs(f(x)) > eps; ++i) {
        x = std::clamp(x - f(x) / derivative(x), a, b);
    }
    return x;
}

void printRoot(const char name[], double (*f)(double), double x, double a, double b, double eps) {
    std::cout << name;
    if (x >= a && x <= b && std::abs(f(x)) <= eps) {
        std::cout << std::fixed << " x = " << x
                  << std::scientific << ", f(x) = " << f(x) << '\n';
    } else {
        std::cout << " Точность не достигнута.\n";
    }
}

bool solve(double (*f)(double), double (*derivative)(double), double a, double b, double eps) {
    const bool found = a <= b && f(a) * f(b) <= 0;
    if (found) {
        printRoot("Простые итерации", f, iterate(f, a, b, eps), a, b, eps);
        printRoot("Секущие", f, secant(f, a, b, eps), a, b, eps);
        printRoot("Ньютон", f, newton(f, derivative, a, b, eps), a, b, eps);
    }
    return found;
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
        std::cout << "Функция 15\n";
        if (!solve(f15, derivative15, std::max(a, 0.7), std::min(b, 0.8), tolerance)) {
            std::cout << "На отрезке нет корня.\n";
        }

        std::cout << "Функция 21\n";
        bool left = solve(f21, derivative21, std::max(a, -6.1), std::min(b, -6.0), tolerance);
        bool right = solve(f21, derivative21, std::max(a, 1.5), std::min(b, 2.0), tolerance);
        if (!left && !right) {
            std::cout << "На отрезке нет корня.\n";
        }
        status = 0;
    }
    return status;
}
