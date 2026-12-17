#include <cstdio>

const int MAX_SIZE = 100;
const int COUNT = 3;

bool readMatrix(FILE* input, int matrix[][MAX_SIZE], int& n, int& low, int& high) {
    bool valid = fscanf(input, "%d%d%d", &n, &low, &high) == 3
                 && n >= 1 && n <= MAX_SIZE && low <= high;
    for (int i = 0; valid && i < n; ++i) {
        for (int j = 0; valid && j < n; ++j) {
            valid = fscanf(input, "%d", &matrix[i][j]) == 1;
        }
    }
    return valid;
}

void writeMatrix(FILE* output, const int matrix[][MAX_SIZE], int n) {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            fprintf(output, "%d%c", matrix[i][j], j == n - 1 ? '\n' : ' ');
        }
    }
}

long long belowMain(const int matrix[][MAX_SIZE], int n, int low, int high) {
    long long product = 1;
    bool found = false;
    for (int i = 1; i < n; ++i) {
        for (int j = 0; j < i; ++j) {
            if (low <= matrix[i][j] && matrix[i][j] <= high) {
                product *= matrix[i][j];
                found = true;
            }
        }
    }
    return found ? product : 0;
}

long long belowSecondary(const int matrix[][MAX_SIZE], int n, int low, int high) {
    long long product = 1;
    bool found = false;
    for (int i = 1; i < n; ++i) {
        for (int j = n - i; j < n; ++j) {
            if (low <= matrix[i][j] && matrix[i][j] <= high) {
                product *= matrix[i][j];
                found = true;
            }
        }
    }
    return found ? product : 0;
}

int main(int argc, char* argv[]) {
    int matrix[COUNT][MAX_SIZE][MAX_SIZE];
    int size[COUNT], low[COUNT], high[COUNT];
    const char names[] = "abc";
    int status = 1;

    FILE* input = argc == 3 ? fopen(argv[1], "r") : nullptr;
    if (argc != 3) {
        fprintf(stderr, "Запуск: lab8 input.txt output.txt\n");
    } else if (!input) {
        fprintf(stderr, "Не удалось открыть входной файл.\n");
    } else {
        bool valid = true;
        for (int k = 0; k < COUNT && valid; ++k) {
            valid = readMatrix(input, matrix[k], size[k], low[k], high[k]);
        }
        fclose(input);
        FILE* output = fopen(argv[2], "w");
        if (!output) {
            fprintf(stderr, "Не удалось открыть выходной файл.\n");
        } else {
            if (!valid) {
                fprintf(output, "Ошибка ввода данных.\n");
            } else if (size[0] == size[1] || size[0] == size[2] || size[1] == size[2]) {
                fprintf(output, "Размеры матриц должны быть разными.\n");
            } else {
                long long sum[COUNT];
                long long maximum = 0;
                int winners = 0;
                for (int k = 0; k < COUNT; ++k) {
                    const long long first = belowMain(matrix[k], size[k], low[k], high[k]);
                    const long long second = belowSecondary(matrix[k], size[k], low[k], high[k]);
                    sum[k] = first + second;
                    fprintf(output, "%c (%d x %d), [%d, %d]\n", names[k], size[k],
                            size[k], low[k], high[k]);
                    writeMatrix(output, matrix[k], size[k]);
                    fprintf(output, "Под главной: %lld\nПод побочной: %lld\nСумма: %lld\n\n",
                            first, second, sum[k]);
                    if (k == 0 || sum[k] > maximum) {
                        maximum = sum[k];
                        winners = 1;
                    } else if (sum[k] == maximum) {
                        ++winners;
                    }
                }
                fprintf(output, "Максимальная сумма: %lld\n", maximum);
                fprintf(output, "%s", winners == 1 ? "Матрица:" : "Максимумы совпадают у матриц:");
                for (int k = 0; k < COUNT; ++k) {
                    if (sum[k] == maximum) {
                        fprintf(output, " %c", names[k]);
                    }
                }
                fprintf(output, "\n");
                status = 0;
            }
            fclose(output);
        }
    }
    return status;
}
