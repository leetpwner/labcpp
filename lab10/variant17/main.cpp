#include <cstdio>

const int LIMIT = 100;

bool readMatrix(FILE* input, int matrix[][LIMIT], int& rows, int& cols) {
    bool valid = fscanf(input, "%d%d", &rows, &cols) == 2
                 && rows > 0 && rows <= LIMIT && cols > 0 && cols <= LIMIT;
    for (int i = 0; valid && i < rows; ++i) {
        for (int j = 0; valid && j < cols; ++j) {
            valid = fscanf(input, "%d", &matrix[i][j]) == 1;
        }
    }
    return valid;
}

void positiveStats(const int matrix[][LIMIT], int rows, int cols, long long& sum, int& count) {
    sum = 0;
    count = 0;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (matrix[i][j] > 0) {
                sum += matrix[i][j];
                ++count;
            }
        }
    }
}

bool hasNegative(const int row[], int length) {
    bool found = false;
    for (int j = 0; j < length && !found; ++j) {
        found = row[j] < 0;
    }
    return found;
}

void writeRows(FILE* output, char name, const int matrix[][LIMIT], int rows, int cols) {
    fprintf(output, "Матрица %c\n", name);
    for (int i = 0; i < rows; ++i) {
        bool negative = hasNegative(matrix[i], cols);
        fprintf(output, "Строка %d: %s\n", i + 1, negative ? "да" : "нет");
    }
}

int main(int argc, char* argv[]) {
    int status = 1;
    FILE* input = argc == 3 ? fopen(argv[1], "r") : nullptr;
    if (argc != 3) {
        fprintf(stderr, "Запуск: lab10 input.txt output.txt\n");
    } else if (!input) {
        fprintf(stderr, "Ошибка открытия файла.\n");
    } else {
        int a[LIMIT][LIMIT], b[LIMIT][LIMIT];
        int rowsA, colsA, rowsB, colsB;
        const bool valid = readMatrix(input, a, rowsA, colsA)
                           && readMatrix(input, b, rowsB, colsB);
        fclose(input);

        FILE* output = fopen(argv[2], "w");
        if (!output) {
            fprintf(stderr, "Ошибка открытия файла.\n");
        } else if (!valid) {
            fprintf(output, "Ошибка ввода данных.\n");
        } else if (rowsA == rowsB && colsA == colsB) {
            fprintf(output, "Размеры матриц должны быть разными.\n");
        } else {
            long long sumA, sumB;
            int countA, countB;
            positiveStats(a, rowsA, colsA, sumA, countA);
            positiveStats(b, rowsB, colsB, sumB, countB);
            const long long difference = sumA * countB - sumB * countA;
            if (countA == 0 && countB == 0) {
                fprintf(output, "Нет положительных элементов в матрице a и в матрице b.\n");
            } else if (countA == 0 || countB == 0) {
                fprintf(output, "Нет положительных элементов в матрице %s.\n",
                        countA == 0 ? "a" : "b");
            } else if (difference < 0) {
                writeRows(output, 'a', a, rowsA, colsA);
            } else if (difference > 0) {
                writeRows(output, 'b', b, rowsB, colsB);
            } else {
                fprintf(output, "Средние равны. Матрица не выбрана.\n");
            }
            status = 0;
        }
        if (output) {
            fclose(output);
        }
    }
    return status;
}
