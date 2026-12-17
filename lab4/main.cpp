#include <climits>
#include <cmath>
#include <cstdio>

int main(int argc, char* argv[]) {
    const int expectedSize = 17 + 1;
    int exitCode = 0;
    std::FILE* file = nullptr;
    int size = 0;
    int a[expectedSize];
    long double x[expectedSize], y[expectedSize];
    long double radius = 0;

    if (argc < 3) {
        std::fprintf(stderr, "Недостаточно параметров!\n");
        exitCode = 1;
    } else {
        file = std::fopen(argv[1], "r");
        if (file == nullptr) {
            std::fprintf(stderr, "Невозможно открыть файл '%s' для чтения\n", argv[1]);
            exitCode = 1;
        }
    }

    if (exitCode == 0) {
        bool inputValid = std::fscanf(file, "%d", &size) == 1 && size == expectedSize;

        for (int i = 0; i < size && inputValid; ++i) {
            long long value;
            if (std::fscanf(file, "%lld", &value) != 1 || value < INT_MIN || value > INT_MAX) {
                inputValid = false;
            } else {
                a[i] = static_cast<int>(value);
            }
        }
        for (int i = 0; i < size && inputValid; ++i) {
            inputValid = std::fscanf(file, "%Lf", &x[i]) == 1 && std::isfinite(x[i]);
        }
        for (int i = 0; i < size && inputValid; ++i) {
            inputValid = std::fscanf(file, "%Lf", &y[i]) == 1 && std::isfinite(y[i]);
        }
        if (inputValid) {
            inputValid =
                std::fscanf(file, "%Lf", &radius) == 1 && std::isfinite(radius) && radius >= 0;
        }

        std::fclose(file);
        if (!inputValid) {
            std::fprintf(stderr, "Некорректные входные данные в файле '%s'\n", argv[1]);
            exitCode = 1;
        }
    }

    if (exitCode == 0) {
        file = std::fopen(argv[2], "w");
        if (file == nullptr) {
            std::fprintf(stderr, "Невозможно открыть файл '%s' для записи\n", argv[2]);
            exitCode = 1;
        } else {
            std::fprintf(file, "Массив A из %d элементов\n", size);
            for (int i = 0; i < size; ++i) {
                std::fprintf(file, "%d%c", a[i], i + 1 == size ? '\n' : ' ');
            }
            std::fprintf(file, "Массив X из %d элементов\n", size);
            for (int i = 0; i < size; ++i) {
                std::fprintf(file, "%Lg%c", x[i], i + 1 == size ? '\n' : ' ');
            }
            std::fprintf(file, "Массив Y из %d элементов\n", size);
            for (int i = 0; i < size; ++i) {
                std::fprintf(file, "%Lg%c", y[i], i + 1 == size ? '\n' : ' ');
            }
            std::fprintf(file, "Радиус круга R = %Lg\n\n", radius);

            int firstOdd = -1;
            for (int i = 0; i < size && firstOdd == -1; ++i) {
                if (a[i] % 2 != 0) {
                    firstOdd = i;
                }
            }

            if (firstOdd != -1) {
                long long minDifference = LLONG_MAX;
                for (int i = 1; i < size; ++i) {
                    const long long current = a[i];
                    const long long previous = a[i - 1];
                    const long long difference = current * current - previous * previous;
                    if (difference < minDifference) {
                        minDifference = difference;
                    }
                }
                std::fprintf(file, "Номер первого нечётного элемента массива A = %d\n",
                             firstOdd + 1);
                std::fprintf(file,
                             "Минимальная разность квадратов соседних элементов массива A = %lld\n",
                             minDifference);
            } else {
                int count = 0;
                long double average = 0;
                for (int i = 0; i < size; ++i) {
                    const long double distance = std::hypot(x[i], y[i]);
                    if (distance <= radius) {
                        ++count;
                    }
                    average += distance / size;
                }
                std::fprintf(file, "В массиве A нет нечётных элементов\n");
                std::fprintf(file, "Количество точек в пределах круга = %d\n", count);
                std::fprintf(file, "Среднее расстояние от начала координат = %.2Lf\n", average);
            }

            const bool writeFailed = std::ferror(file) != 0;
            if (std::fclose(file) != 0 || writeFailed) {
                std::fprintf(stderr, "Ошибка записи в файл '%s'\n", argv[2]);
                exitCode = 1;
            }
        }
    }

    return exitCode;
}
