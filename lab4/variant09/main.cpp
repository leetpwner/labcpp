#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
    const int N = 9 + 1;
    int size = 0;
    double a[N];
    double c[N];
    double left;
    double right;
    double r;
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
        valid = valid && std::fscanf(file, "%lf", &left) == 1 && std::isfinite(left);
        valid = valid && std::fscanf(file, "%lf", &right) == 1 && std::isfinite(right);
        valid = valid && std::fscanf(file, "%lf", &r) == 1 && std::isfinite(r);
        valid = valid && left <= right;
        std::fclose(file);

        if (!valid) {
            std::fprintf(stderr, "Некорректные входные данные\n");
        } else if ((file = std::fopen(argv[2], "w")) == nullptr) {
            std::fprintf(stderr, "Невозможно открыть файл '%s' для записи\n", argv[2]);
        } else {
            // Поиск с досрочным выходом
            int first = -1;
            for (int i = 0; i < size && first == -1; ++i) {
                if (left <= a[i] && a[i] <= right) {
                    first = i;
                }
            }

            if (first != -1) {
                std::fprintf(file, "Первый номер = %d\n", first + 1);
                int count = 0;
                double sum = 0;
                for (int i = 0; i < size; ++i) {
                    double value = a[i] * c[i];
                    if (value <= r) {
                        ++count;
                        sum += value;
                    }
                }
                std::fprintf(file, "Количество = %d\n", count);
                std::fprintf(file, "Сумма = %.2f\n", sum);
            } else {
                std::fprintf(file, "Совпадений нет\n");
                double best = 0;
                int pos = -1;
                for (int i = 0; i < size / 2; ++i) {
                    double value = std::abs(a[i]) - std::abs(a[size - 1 - i]);
                    if (pos == -1 || value < best) {
                        best = value;
                        pos = i;
                    }
                }
                if (pos >= 0) {
                    std::fprintf(file, "Экстремум = %.2f\n", best);
                } else {
                    std::fprintf(file, "Экстремум = не определено\n");
                }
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
