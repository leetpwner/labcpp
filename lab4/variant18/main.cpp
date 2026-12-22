#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
    const int N = 18 + 1;
    int size = 0;
    int a[N];
    double x[N];
    double y[N];
    double xt;
    double yt;
    double b;
    int status = 1;
    std::FILE* file = nullptr;

    if (argc < 3) {
        std::fprintf(stderr, "Недостаточно параметров!\n");
    } else if ((file = std::fopen(argv[1], "r")) == nullptr) {
        std::fprintf(stderr, "Невозможно открыть файл '%s' для чтения\n", argv[1]);
    } else {
        bool valid = std::fscanf(file, "%d", &size) == 1 && size == N;
        for (int i = 0; valid && i < size; ++i) {
            valid = std::fscanf(file, "%d", &a[i]) == 1;
        }
        for (int i = 0; valid && i < size; ++i) {
            valid = std::fscanf(file, "%lf", &x[i]) == 1 && std::isfinite(x[i]);
        }
        for (int i = 0; valid && i < size; ++i) {
            valid = std::fscanf(file, "%lf", &y[i]) == 1 && std::isfinite(y[i]);
        }
        valid = valid && std::fscanf(file, "%lf", &xt) == 1 && std::isfinite(xt);
        valid = valid && std::fscanf(file, "%lf", &yt) == 1 && std::isfinite(yt);
        valid = valid && std::fscanf(file, "%lf", &b) == 1 && std::isfinite(b);
        std::fclose(file);

        if (!valid) {
            std::fprintf(stderr, "Некорректные входные данные\n");
        } else if ((file = std::fopen(argv[2], "w")) == nullptr) {
            std::fprintf(stderr, "Невозможно открыть файл '%s' для записи\n", argv[2]);
        } else {
            // Поиск с досрочным выходом
            int first = -1;
            for (int i = 0; i < size && first == -1; ++i) {
                if (a[i] % 2 != 0) {
                    first = i;
                }
            }

            if (first != -1) {
                std::fprintf(file, "Первый номер = %d\n", first + 1);
                int count = 0, used = 0;
                double sx = 0, sy = 0;
                for (int i = 0; i < size; ++i) {
                    if (std::hypot(x[i] - xt, y[i] - yt) > b) {
                        ++count;
                    }
                    if (x[i] != xt || y[i] != yt) {
                        sx += x[i];
                        sy += y[i];
                        ++used;
                    }
                }
                std::fprintf(file, "Количество = %d\n", count);
                if (used > 0) {
                    std::fprintf(file, "Среднее X = %.2f\n", sx / used);
                } else {
                    std::fprintf(file, "Среднее X = не определено\n");
                }
                if (used > 0) {
                    std::fprintf(file, "Среднее Y = %.2f\n", sy / used);
                } else {
                    std::fprintf(file, "Среднее Y = не определено\n");
                }
            } else {
                std::fprintf(file, "Совпадений нет\n");
                double high = std::abs(1.0 * a[0]), low = high;
                for (int i = 1; i < size; ++i) {
                    double value = std::abs(1.0 * a[i]);
                    if (value > high) {
                        high = value;
                    }
                    if (value < low) {
                        low = value;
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
