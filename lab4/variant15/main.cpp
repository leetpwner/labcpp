#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
    const int N = 15 + 1;
    int size = 0;
    double a[N];
    double x[N];
    double y[N];
    int status = 1;
    std::FILE* file = nullptr;

    if (argc < 3) {
        std::fprintf(stderr, "Недостаточно параметров!\n");
    } else if ((file = std::fopen(argv[1], "r")) == nullptr) {
        std::fprintf(stderr, "Невозможно открыть файл '%s' для чтения\n", argv[1]);
    } else {
        bool valid = std::fscanf(file, "%d", &size) == 1 && size == N;
        for (int i = 0; valid && i < size; ++i) {
            valid = std::fscanf(file, "%lf", &a[i]) == 1 && std::isfinite(a[i]);
        }
        for (int i = 0; valid && i < size; ++i) {
            valid = std::fscanf(file, "%lf", &x[i]) == 1 && std::isfinite(x[i]);
        }
        for (int i = 0; valid && i < size; ++i) {
            valid = std::fscanf(file, "%lf", &y[i]) == 1 && std::isfinite(y[i]);
        }
        std::fclose(file);

        if (!valid) {
            std::fprintf(stderr, "Некорректные входные данные\n");
        } else if ((file = std::fopen(argv[2], "w")) == nullptr) {
            std::fprintf(stderr, "Невозможно открыть файл '%s' для записи\n", argv[2]);
        } else {
            // Поиск с досрочным выходом
            int first = -1;
            for (int i = 0; i < size && first == -1; ++i) {
                if (a[i] < 0) {
                    first = i;
                }
            }

            if (first != -1) {
                std::fprintf(file, "Первый номер = %d\n", first + 1);
                int pos = 0, posAbs = 0;
                for (int i = 1; i < size; ++i) {
                    if (a[i] > a[pos]) {
                        pos = i;
                    }
                    if (std::abs(a[i]) > std::abs(a[posAbs])) {
                        posAbs = i;
                    }
                }
                std::fprintf(file, "Номер максимума = %d\n", pos + 1);
                std::fprintf(file, "Номер максимума модуля = %d\n", posAbs + 1);
                std::fprintf(file, "Максимальный модуль = %.2f\n", std::abs(a[posAbs]));
            } else {
                std::fprintf(file, "Совпадений нет\n");
                int count = 0;
                double sum = 0;
                for (int i = 0; i < size; ++i) {
                    if (y[i] > x[i]) {
                        ++count;
                    }
                    sum += std::hypot(x[i], y[i]);
                }
                std::fprintf(file, "Количество = %d\n", count);
                std::fprintf(file, "Сумма расстояний = %.2f\n", sum);
            }

            bool written = !std::ferror(file);
            if (std::fclose(file) == 0 && written) {
                status = 0;
            } else {
                std::fprintf(stderr, "Ошибка записи файла\n");
            }
        }
    }
    return status;
}
