#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
    const int N = 31 + 1;
    int size = 0;
    double a[N];
    double r[N];
    double target;
    double b;
    double d;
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
            valid = std::fscanf(file, "%lf", &r[i]) == 1 && std::isfinite(r[i]) && r[i] >= 0;
        }
        valid = valid && std::fscanf(file, "%lf", &target) == 1 && std::isfinite(target);
        valid = valid && std::fscanf(file, "%lf", &b) == 1 && std::isfinite(b);
        valid = valid && std::fscanf(file, "%lf", &d) == 1 && std::isfinite(d);
        valid = valid && b > 0 && d > 0;
        std::fclose(file);

        if (!valid) {
            std::fprintf(stderr, "Некорректные входные данные\n");
        } else if ((file = std::fopen(argv[2], "w")) == nullptr) {
            std::fprintf(stderr, "Невозможно открыть файл '%s' для записи\n", argv[2]);
        } else {
            // Поиск с досрочным выходом
            int first = -1;
            for (int i = 0; i < size && first == -1; ++i) {
                if (a[i] * a[i] > target) {
                    first = i;
                }
            }

            if (first != -1) {
                std::fprintf(file, "Первый номер = %d\n", first + 1);
                int length = 0, longest = 0;
                for (int i = 0; i < size; ++i) {
                    if (a[i] > 0) {
                        ++length;
                    } else {
                        length = 0;
                    }
                    if (length > longest) {
                        longest = length;
                    }
                }
                std::fprintf(file, "Максимальная длина = %d\n", longest);
            } else {
                std::fprintf(file, "Совпадений нет\n");
                double sum = 0;
                int count = 0;
                for (int i = 0; i < size; ++i) {
                    if (2 * r[i] <= b && 2 * r[i] <= d) {
                        ++count;
                        sum += 2 * std::acos(-1.0) * r[i];
                    }
                }
                std::fprintf(file, "Количество = %d\n", count);
                if (count > 0) {
                    std::fprintf(file, "Средняя длина = %.2f\n", sum / count);
                } else {
                    std::fprintf(file, "Средняя длина = не определено\n");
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
