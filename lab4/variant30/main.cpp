#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
    const int N = 30 + 1;
    int size = 0;
    double x[N];
    double y[N];
    double z[N];
    int status = 1;
    std::FILE* file = nullptr;

    if (argc < 3) {
        std::fprintf(stderr, "Недостаточно параметров!\n");
    } else if ((file = std::fopen(argv[1], "r")) == nullptr) {
        std::fprintf(stderr, "Невозможно открыть файл '%s' для чтения\n", argv[1]);
    } else {
        bool valid = std::fscanf(file, "%d", &size) == 1 && size == N;
        for (int i = 0; valid && i < size; ++i) {
            valid = std::fscanf(file, "%lf", &x[i]) == 1 && std::isfinite(x[i]);
        }
        for (int i = 0; valid && i < size; ++i) {
            valid = std::fscanf(file, "%lf", &y[i]) == 1 && std::isfinite(y[i]);
        }
        for (int i = 0; valid && i < size; ++i) {
            valid = std::fscanf(file, "%lf", &z[i]) == 1 && std::isfinite(z[i]);
        }
        std::fclose(file);

        if (!valid) {
            std::fprintf(stderr, "Некорректные входные данные\n");
        } else if ((file = std::fopen(argv[2], "w")) == nullptr) {
            std::fprintf(stderr, "Невозможно открыть файл '%s' для записи\n", argv[2]);
        } else {
            // Поиск с досрочным выходом
            int first = -1;
            for (int i = 1; i < size - 1 && first == -1; ++i) {
                if (std::abs((x[i + 1] - x[i]) - (x[1] - x[0])) > 1e-9) {
                    first = i;
                }
            }

            if (first != -1) {
                std::fprintf(file, "Первый номер = %d\n", first + 1);
                double best = 0;
                int pos = -1;
                for (int i = 1; i < size; ++i) {
                    double value = std::abs(y[i]) - std::abs(y[i - 1]);
                    if (pos == -1 || value > best) {
                        best = value;
                        pos = i;
                    }
                }
                if (pos >= 0) {
                    std::fprintf(file, "Экстремум = %.2f\n", best);
                } else {
                    std::fprintf(file, "Экстремум = не определено\n");
                }
            } else {
                std::fprintf(file, "Совпадений нет\n");
                for (int i = 0; i < size; ++i) {
                    if (x[i] > y[i]) {
                        double temp = x[i];
                        x[i] = y[i];
                        y[i] = temp;
                    }
                    if (y[i] > z[i]) {
                        double temp = y[i];
                        y[i] = z[i];
                        z[i] = temp;
                    }
                    if (x[i] > y[i]) {
                        double temp = x[i];
                        x[i] = y[i];
                        y[i] = temp;
                    }
                }
                std::fprintf(file, "X =");
                for (int i = 0; i < size; ++i) {
                    std::fprintf(file, " %.2f", static_cast<double>(x[i]));
                }
                std::fprintf(file, "\n");
                std::fprintf(file, "Y =");
                for (int i = 0; i < size; ++i) {
                    std::fprintf(file, " %.2f", static_cast<double>(y[i]));
                }
                std::fprintf(file, "\n");
                std::fprintf(file, "Z =");
                for (int i = 0; i < size; ++i) {
                    std::fprintf(file, " %.2f", static_cast<double>(z[i]));
                }
                std::fprintf(file, "\n");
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
