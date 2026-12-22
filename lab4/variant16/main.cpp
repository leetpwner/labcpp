#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
    const int N = 16 + 1;
    int size = 0;
    double a[N];
    double b[N];
    double c[N];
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
            valid = std::fscanf(file, "%lf", &b[i]) == 1 && std::isfinite(b[i]);
        }
        for (int i = 0; valid && i < size; ++i) {
            valid = std::fscanf(file, "%lf", &c[i]) == 1 && std::isfinite(c[i]);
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
                if (a[i] < 0 || b[i] < 0 || c[i] < 0) {
                    first = i;
                }
            }

            if (first != -1) {
                std::fprintf(file, "Первый номер = %d\n", first + 1);
                double best = 0;
                int pos = -1;
                for (int i = 0; i < size; ++i) {
                    if (std::isfinite(std::pow(a[i], c[i]))) {
                        double value = std::pow(a[i], c[i]);
                        if (pos == -1 || value < best) {
                            best = value;
                            pos = i;
                        }
                    }
                }
                if (pos >= 0) {
                    std::fprintf(file, "Номер = %d\n", pos + 1);
                } else {
                    std::fprintf(file, "Номер = не определено\n");
                }
            } else {
                std::fprintf(file, "Совпадений нет\n");
                int count = 0;
                double sum = 0;
                for (int i = 0; i < size; ++i) {
                    if (a[i] + b[i] > c[i] && a[i] + c[i] > b[i] && b[i] + c[i] > a[i]) {
                        ++count;
                        sum += a[i] + b[i] + c[i];
                    }
                }
                std::fprintf(file, "Треугольников = %d\n", count);
                std::fprintf(file, "Сумма периметров = %.2f\n", sum);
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
