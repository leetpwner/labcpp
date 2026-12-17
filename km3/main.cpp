#include <fstream>
#include <iostream>

const int maxSize = 100;
const int outsideLimit = -1;

bool readData(std::istream& input, int a[][maxSize], int b[][maxSize], int& rowsA, int& colsA,
              int& rowsB, int& colsB, int& limit);
void writeResult(std::ostream& output, int countA, int countB);

int checkRow(const int row[], int columns, int limit) {
    long long sum = 0;
    bool withinLimit = true;

    for (int j = 0; j < columns && withinLimit; ++j) {
        const int element = row[j];
        withinLimit = element > -limit && element < limit;
        if (withinLimit) {
            sum += element;
        }
    }

    int result = outsideLimit;
    if (withinLimit) {
        result = sum < 0 ? 1 : 0;
    }
    return result;
}

int main(int argc, char* argv[]) {
    int a[maxSize][maxSize];
    int b[maxSize][maxSize];
    int rowsA, colsA, rowsB, colsB, limit;
    int countA = 0;
    int countB = 0;
    int exitCode = 0;

    if (argc != 3) {
        std::cerr << "Укажите входной и выходной файлы.\n";
        exitCode = 1;
    } else {
        std::ifstream input(argv[1]);
        if (!input) {
            std::cerr << "Невозможно открыть файл '" << argv[1] << "' для чтения.\n";
            exitCode = 1;
        } else if (!readData(input, a, b, rowsA, colsA, rowsB, colsB, limit) || limit <= 0) {
            std::cerr << "Некорректные входные данные в файле '" << argv[1] << "'.\n";
            exitCode = 1;
        }
    }

    if (exitCode == 0) {
        for (int i = 0; i < rowsA && countA != outsideLimit; ++i) {
            const int rowResult = checkRow(a[i], colsA, limit);
            countA = rowResult == outsideLimit ? outsideLimit : countA + rowResult;
        }

        for (int i = 0; i < rowsB && countB != outsideLimit; ++i) {
            const int rowResult = checkRow(b[i], colsB, limit);
            countB = rowResult == outsideLimit ? outsideLimit : countB + rowResult;
        }

        std::ofstream output(argv[2]);
        if (!output) {
            std::cerr << "Невозможно открыть файл '" << argv[2] << "' для записи.\n";
            exitCode = 1;
        } else {
            writeResult(output, countA, countB);
            output.close();
            if (!output) {
                std::cerr << "Ошибка записи в файл '" << argv[2] << "'.\n";
                exitCode = 1;
            }
        }
    }

    return exitCode;
}
