#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
    const int N = 21 + 1;
    int size = 0;
    double a[N];
    double c[N];
    double left;
    double right;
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
                if (a[i] < left || a[i] > right) {
                    first = i;
                }
            }

            if (first != -1) {
                std::fprintf(file, "Первый номер = %d\n", first + 1);
                int count = 0;
                for (int i = 0; i < size; ++i) {
                    if (a[i] <= 0) {
                        a[i] = std::abs(c[i]);
                        ++count;
                    }
                }
                std::fprintf(file, "A =");
                for (int i = 0; i < size; ++i) {
                    std::fprintf(file, " %.2f", static_cast<double>(a[i]));
                }
                std::fprintf(file, "\n");
                std::fprintf(file, "Замен = %d\n", count);
            } else {
                std::fprintf(file, "Совпадений нет\n");
                double product = 1, sum = 0;
                double best = 0;
                int pos = -1;
                for (int i = 0; i < size; ++i) {
                    sum += a[i];
                    product *= a[i];
                    if (product != 0) {
                        double value = sum / product;
                        if (pos == -1 || value > best) {
                            best = value;
                            pos = i;
                        }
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
