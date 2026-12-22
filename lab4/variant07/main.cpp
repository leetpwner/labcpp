#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
    const int N = 7 + 1;
    int size = 0;
    double a[N];
    double c[N];
    double target;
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
            valid = std::fscanf(file, "%lf", &c[i]) == 1 && std::isfinite(c[i]);
        }
        valid = valid && std::fscanf(file, "%lf", &target) == 1 && std::isfinite(target);
        std::fclose(file);

        if (!valid) {
            std::fprintf(stderr, "Некорректные входные данные\n");
        } else if ((file = std::fopen(argv[2], "w")) == nullptr) {
            std::fprintf(stderr, "Невозможно открыть файл '%s' для записи\n", argv[2]);
        } else {
            // Поиск с досрочным выходом
            int first = -1;
            for (int i = 0; i < size && first == -1; ++i) {
                if (a[i] > target) {
                    first = i;
                }
            }

            if (first != -1) {
                std::fprintf(file, "Первый номер = %d\n", first + 1);
                int count = 0;
                double sum = 0;
                for (int i = 0; i < size; ++i) {
                    if (a[i] == c[i]) {
                        ++count;
                    }
                    sum += a[i];
                }
                std::fprintf(file, "Равных пар = %d\n", count);
                std::fprintf(file, "Среднее A = %.2f\n", sum / size);
            } else {
                std::fprintf(file, "Совпадений нет\n");
                double high = c[0], low = c[0];
                for (int i = 1; i < size; ++i) {
                    if (c[i] > high) {
                        high = c[i];
                    }
                    if (c[i] < low) {
                        low = c[i];
                    }
                }
                std::fprintf(file, "Разность = %.2f\n", high - low);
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
