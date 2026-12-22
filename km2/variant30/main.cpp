#include <fstream>
#include <iostream>

const int maxSize = 100;

bool readData(std::istream& input, int a[][maxSize], int b[][maxSize],
              int& rowsA, int& colsA, int& rowsB, int& colsB);
void writeResult(std::ostream& output, const int maxA[], int sizeA,
                 const int maxB[], int sizeB);

int rowMaximum(const int row[], int columns) {
    int maximum = 0;
    for (int j = 0; j < columns && maximum >= 0; ++j) {
        if (row[j] < 0 || row[j] > maximum) {
            maximum = row[j];
        }
    }
    return maximum;
}

int makeArray(const int matrix[][maxSize], int rows, int columns, int result[]) {
    int size = rows;
    for (int i = 0; i < rows && size != 0; ++i) {
        result[i] = rowMaximum(matrix[i], columns);
        if (result[i] < 0) {
            size = 0;
        }
    }
    return size;
}

int main(int argc, char* argv[]) {
    int a[maxSize][maxSize], b[maxSize][maxSize];
    int rowsA, colsA, rowsB, colsB;
    int exitCode = 1;

    if (argc != 3) {
        std::cerr << "Укажите входной и выходной файлы.\n";
    } else {
        std::ifstream input(argv[1]);
        if (!input) {
            std::cerr << "Ошибка открытия входного файла.\n";
        } else if (!readData(input, a, b, rowsA, colsA, rowsB, colsB)) {
            std::cerr << "Ошибка ввода данных.\n";
        } else {
            int maxA[maxSize], maxB[maxSize];
            int sizeA = makeArray(a, rowsA, colsA, maxA);
            int sizeB = makeArray(b, rowsB, colsB, maxB);

            std::ofstream output(argv[2]);
            if (!output) {
                std::cerr << "Ошибка открытия выходного файла.\n";
            } else {
                writeResult(output, maxA, sizeA, maxB, sizeB);
                output.close();
                if (output) {
                    exitCode = 0;
                } else {
                    std::cerr << "Ошибка записи.\n";
                }
            }
        }
    }
    return exitCode;
}
